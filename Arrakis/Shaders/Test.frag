#version 450
#extension GL_ARB_separate_shader_objects : enable

#define SPACE_PARTITIONING 2
#define SPACE_PARTITIONING_LEAF 4

#define INFINITY 100000
#define EPSILON 0.00001f

#define DEBUG

const float luminance_stepsize = 0.05;
const float SHADOWRANGE = 3;
const vec2 shadow_stepsize = vec2(0.05, SHADOWRANGE);

const vec2 stepsize_limit = vec2(0.005, 0.05);
const float min_stepsize = 0.0005;
const float fixedstepsize = 0.01;
const float STEPSIZE_SHADOW = 0.05;
const float photonrange = 0.003f;
const float earlyterminationlimit = 0.01f;

layout(location = 0) out vec4 outColor;

layout(location = 0) in vec3 fragColor;
layout(location = 1) smooth in vec3 worldpos;

struct TransferSettings
{
    vec4 options;
};

layout(std140, set = 1, binding = 0) readonly uniform param_block {
    vec4 campos;
    ivec4 options;
    TransferSettings transfer;
}
params;

struct InnerNode
{
    int nodes[SPACE_PARTITIONING * SPACE_PARTITIONING * SPACE_PARTITIONING];
};

struct LeafNode
{
    float density[SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF];
    uint material[SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF];
    //SphericalHarmonics lighting[8];
    uvec4 lightingData;
    vec4 position;
};

layout(std430, set = 1, binding = 1) readonly buffer InnerVolumeBlock {
    ivec4 dim;  //dim.xyz, starting index: 0->none, (+)->inner node, (-)->leafnode
    vec4 size;
    InnerNode blocks[];
}
innervolume;

layout(std430, set = 1, binding = 2) readonly buffer LeafVolumeBlock {
    LeafNode voxels[];
}
leafvolume;

struct RayState
{
    float lastlight;  //distance to last light
    vec3 dir;
    vec3 pos;
    int node;
    vec3 spacesize;
    vec3 spacepos;
    float distance;
    float range;
    float density;
    uint material;
    vec3 luminance;
    vec3 normal;
#ifdef DEBUG
    uvec4 testdata;  //stepcount; reconstruct; interpolation count
#endif
};

struct Ray
{
    vec3 o;
    vec3 d;
};

uvec3 getSign(vec3 invDir) {
    uvec3 sign;
    sign.x = (invDir.x < 0) ? 1 : 0;
    sign.y = (invDir.y < 0) ? 1 : 0;
    sign.z = (invDir.z < 0) ? 1 : 0;
    return sign;
}

bool cube(vec3 org, vec3 dir, out float near, out float far) {
    vec3 voxelsize = innervolume.size.xyz / innervolume.dim.xyz;
    org /= innervolume.size.xyz - voxelsize;
    dir = normalize(dir / (innervolume.size.xyz - voxelsize));
    //org /= SCALE;
    //dir /= SCALE;
    // compute intersection of ray with all six bbox planes
    vec3 invR = 1.0 / dir;
    vec3 tbot = invR * (0.0f - org);
    vec3 ttop = invR * (1.0f - org);

    // re-order intersections to find smallest and largest on each axis
    vec3 tmin = min(ttop, tbot);
    vec3 tmax = max(ttop, tbot);

    // find the largest tmin and the smallest tmax
    vec2 t0 = max(tmin.xx, tmin.yz);
    near = max(t0.x, t0.y);
    t0 = min(tmax.xx, tmax.yz);
    far = min(t0.x, t0.y);

    // check for hit
    near = near < 0 ? 0 : near;
    return near < far;  // && far > 0.0;
}

bool GetRayState(vec3 origin, vec3 dir, float near, float far, inout RayState state) {
    origin += dir * near;
    float maxdistance = far - near;
    state.dir = dir;
    vec2 hit;
    bool ret;  // = cube(origin, dir, hit.x, hit.y);
    hit.y = min(hit.y, maxdistance);
    hit.x = min(max(0, hit.x), hit.y);
    origin += dir * hit.x;
    state.range = hit.y - hit.x;
    state.pos = origin;  //min(max(origin, vec3(0)), innervolume.size.xyz-EPSILON);
    state.node = innervolume.dim.w;

    //org /= innervolume.size.xyz;
    //dir = normalize(dir/innervolume.size.xyz);

    state.luminance = vec3(0);  //TODO: calc luminance
    state.lastlight = INFINITY;
    state.spacepos = vec3(0);
    state.spacesize = vec3(0);
#ifdef DEBUG
    state.testdata = uvec4(0);
#endif
    return ret;
}

float min(vec3 v) {
    return min(min(v.x, v.y), v.z);
}

float max(vec3 v) {
    return max(max(v.x, v.y), v.z);
}

bool inside(vec3 pos, vec3 a, vec3 b) {
    return pos.x >= a.x && pos.x < b.x && pos.y >= a.y && pos.y < b.y && pos.z >= a.z
           && pos.z < b.z;
}

bool isLeaf(int node) {
    return node < 0;
}

float EstimateDistance(vec3 spaceposa, vec3 spaceposb, vec3 voxelsize, inout RayState state,
                       vec2 steplimit) {
    /*if (state.pos.x > 0.5) return steplimit.x;
	else return steplimit.y;*/
    vec3 dists = vec3(
      (state.dir.x > 0) ? (spaceposb.x - voxelsize.x - state.pos.x) : (state.pos.x - spaceposa.x),
      (state.dir.y > 0) ? (spaceposb.y - voxelsize.y - state.pos.y) : (state.pos.y - spaceposa.y),
      (state.dir.z > 0) ? (spaceposb.z - voxelsize.z - state.pos.z) : (state.pos.z - spaceposa.z));
    float s = clamp(min(dists), steplimit.x, steplimit.y);
    //s = max(fixedstepsize, floor(s/fixedstepsize)*fixedstepsize);
    //float s = fixedstepsize;
    return min(s, state.range);
    //return min(steplimit.x, state.range);
}

float SampleVolume(vec3 pos, inout int node, inout vec3 spacepos,
                   inout vec3 spacesize)  //return steps distance
{
    if (!inside(pos, spacepos, spacepos + spacesize)) {
        spacesize = innervolume.size.xyz;
        spacepos = vec3(0);
        node = innervolume.dim.w;  //starting node
        while (node > 0) {         //existing inner node (not leaf, not nullptr)
            uvec3 intCoord = uvec3(SPACE_PARTITIONING * (pos - spacepos) / spacesize);
            intCoord = min(uvec3(SPACE_PARTITIONING - 1), max(intCoord, uvec3(0)));
            node = innervolume.blocks[node - 1]
                     .nodes[intCoord.z * SPACE_PARTITIONING * SPACE_PARTITIONING
                            + intCoord.y * SPACE_PARTITIONING + intCoord.x];
            spacesize /= SPACE_PARTITIONING;
            spacepos += spacesize * intCoord;
        }
    }
    if (node == 0) {  //empty space
        //distance = EstimatePushDistance(spacepos, spacepos+spacesize, state, steplimit);
        return 0;
    }
    else {
        int lnode = -node - 1;
        uvec3 intCoord = uvec3(SPACE_PARTITIONING_LEAF * ((pos - spacepos) / spacesize));
        //uvec3 intCoord = uvec3(1);
        intCoord = min(uvec3(SPACE_PARTITIONING_LEAF - 1), max(intCoord, uvec3(0)));
        float density = leafvolume.voxels[lnode]
                          .density[intCoord.z * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF
                                   + intCoord.y * SPACE_PARTITIONING_LEAF + intCoord.x];
        //uint material = leafvolume.voxels[lnode].material[intCoord.z * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF + intCoord.y * SPACE_PARTITIONING_LEAF + intCoord.x];
        //density = material == 0 ? 0 : density;
        return density;
    }
}

void ReconstructVolume(inout RayState state, vec2 steplimit) {
    vec3 voxelsize = innervolume.size.xyz / innervolume.dim.xyz;
    state.distance = fixedstepsize;

    if (inside(state.pos, vec3(0), innervolume.size.xyz - voxelsize)) {
#ifdef DEBUG
        state.testdata.y = state.testdata.y + 1;
#endif
        //state.distance = fixedstepsize;
        vec3 uvs = state.pos / voxelsize;
        uvs -= floor(uvs);

        float c000 = SampleVolume(state.pos, state.node, state.spacepos, state.spacesize);

        //state.density = isLeaf(state.node) ? 1 : 0;
        //state.distance = min(fixedstepsize, state.range);
        //return;

        vec3 sb = state.spacepos + state.spacesize;
        //state.distance = min(fixedstepsize, state.range); //EstimateDistance(state.spacepos, sb, voxelsize, state, steplimit);
        vec3 p = state.pos + voxelsize;
        if (p.x >= sb.x || p.y >= sb.y || p.z >= sb.z
            || isLeaf(state.node)) {  //only interpolate if the other samples might be different

#ifdef DEBUG
            state.testdata.z = state.testdata.z + 1;
#endif
            //state.density = c000 + 1;
            //state.distance = min(fixedstepsize, state.range);
            //return;
            state.distance = min(fixedstepsize, state.range);
            int node = state.node;
            vec3 spacepos = state.spacepos;
            vec3 spacesize = state.spacesize;
            float distance;
            float c001 =
              SampleVolume(state.pos + vec3(0, 0, 1) * voxelsize, node, spacepos, spacesize);
            float c010 =
              SampleVolume(state.pos + vec3(0, 1, 0) * voxelsize, node, spacepos, spacesize);
            float c011 =
              SampleVolume(state.pos + vec3(0, 1, 1) * voxelsize, node, spacepos, spacesize);
            float c100 =
              SampleVolume(state.pos + vec3(1, 0, 0) * voxelsize, node, spacepos, spacesize);
            float c101 =
              SampleVolume(state.pos + vec3(1, 0, 1) * voxelsize, node, spacepos, spacesize);
            float c110 =
              SampleVolume(state.pos + vec3(1, 1, 0) * voxelsize, node, spacepos, spacesize);
            float c111 =
              SampleVolume(state.pos + vec3(1, 1, 1) * voxelsize, node, spacepos, spacesize);

            state.normal =
              normalize(-vec3(-c000 * (1 - uvs.y) * (1 - uvs.z) - c001 * (1 - uvs.y) * uvs.z
                                - c010 * uvs.y * (1 - uvs.z) - c011 * uvs.y * uvs.z
                                + c100 * (1 - uvs.y) * (1 - uvs.z) + c101 * (1 - uvs.y) * uvs.z
                                + c110 * uvs.y * (1 - uvs.z) + c111 * uvs.y * uvs.z,
                              -c000 * (1 - uvs.x) * (1 - uvs.z) - c001 * (1 - uvs.x) * uvs.z
                                + c010 * (1 - uvs.x) * (1 - uvs.z) + c011 * (1 - uvs.x) * uvs.z
                                - c100 * uvs.x * (1 - uvs.z) - c101 * uvs.x * uvs.z
                                + c110 * uvs.x * (1 - uvs.z) + c111 * uvs.x * uvs.z,
                              -c000 * (1 - uvs.x) * (1 - uvs.y) + c001 * (1 - uvs.x) * (1 - uvs.y)
                                - c010 * (1 - uvs.x) * uvs.y + c011 * (1 - uvs.x) * uvs.y
                                - c100 * uvs.x * (1 - uvs.y) + c101 * uvs.x * (1 - uvs.y)
                                - c110 * uvs.x * uvs.y + c111 * uvs.x * uvs.y));

            float c00 = c000 * (1.0 - uvs.x) + c100 * uvs.x;
            float c01 = c001 * (1.0 - uvs.x) + c101 * uvs.x;
            float c10 = c010 * (1.0 - uvs.x) + c110 * uvs.x;
            float c11 = c011 * (1.0 - uvs.x) + c111 * uvs.x;

            float c0 = c00 * (1.0 - uvs.y) + c10 * uvs.y;
            float c1 = c01 * (1.0 - uvs.y) + c11 * uvs.y;

            state.density = c0 * (1.0 - uvs.z) + c1 * uvs.z;

            //c000 * (1-x)*(1-y)*(1-z)
            //c001 * (1-x)*(1-y)*z
            //c010 * (1-x)*y*(1-z)
            //c011 * (1-x)*y*z
            //c100 * x*(1-y)*(1-z)
            //c101 * x*(1-y)*z
            //c110 * x*y*(1-z)
            //c111 * x*y*z
            //ddensity/dx = -c000*(1-y)*(1-z) - c001*(1-y)*z - c010*y*(1-z) - c011*y*z + c100*(1-y)*(1-z) + c101*(1-y)*z + c110*y*(1-z) + c111*y*z
            //ddensity/dy = -c000*(1-x)*(1-z) - c001*(1-x)*z + c010*(1-x)*(1-z) + c011*(1-x)*z - c100*x*(1-z) - c101*x*z + c110*x*(1-z) + c111*x*z
            //ddensity/dz = -c000*(1-x)*(1-y) + c001*(1-x)*(1-y) - c010*(1-x)*y + c011*(x-1)*y * c100*x*(1-y) + c101*x*(1-y) - c110*x*y + c111*x*y
        }
        else {
            //state.density = 0;
            //state.distance = min(fixedstepsize, state.range);
            //return;
            state.density = c000;
            state.normal = -state.dir;
            state.distance =
              min(EstimateDistance(state.spacepos, sb, voxelsize, state, steplimit), state.range);
        }
    }
}

void ReconstructVolumeLowQuality(inout RayState state, vec2 steplimit) {
    vec3 voxelsize = innervolume.size.xyz / (innervolume.dim.xyz - 1);
    state.distance = fixedstepsize;
    if (inside(state.pos, vec3(0), innervolume.size.xyz - voxelsize)) {
        state.density = SampleVolume(state.pos, state.node, state.spacepos, state.spacesize);
    }
    else
        state.density = 0;
}

bool StepState(inout RayState state, vec2 steplimit) {
#ifdef DEBUG
    state.testdata.x = state.testdata.x + 1;
#endif

    ReconstructVolume(state, steplimit);
    //state.material = Transfer(state.density);
    //PushPosition(state.pos, state.dir, state.distance, spacepos, spacesize);
    state.pos = state.pos + state.dir * state.distance;

    bool ret = state.range > 0;
    state.range -= state.distance;
    state.lastlight += state.distance;
    return ret;
}

bool StepStateLowQuality(inout RayState state, vec2 steplimit) {
    ReconstructVolumeLowQuality(state, steplimit);
    //state.material = Transfer(state.density);
    //PushPosition(state.pos, state.dir, state.distance, spacepos, spacesize);
    state.pos = state.pos + state.dir * state.distance;

    bool ret = state.range > 0;
    state.range -= state.distance;
    state.lastlight += state.distance;
    return ret;
}

void main() {
    Ray r;
    r.o = vec3(params.campos);
    r.d = normalize(worldpos - r.o);

    vec3 color = vec3(0.0, 0.0, 0.0);

    vec3 scatteredLuminance = vec3(0.0, 0.0, 0.0);
    vec3 transmittance = vec3(1.0);

    RayState rayState;

    if (GetRayState(r.o, r.d, 0, length(worldpos - r.o), rayState)) {
        // while (max(transmittance) > earlyterminationlimit && StepState(rayState, stepsize_limit)) {
        //     if (rayState.density == 0)
        //         continue;
        // }
    }

    outColor = vec4(fragColor, 1.0);
}