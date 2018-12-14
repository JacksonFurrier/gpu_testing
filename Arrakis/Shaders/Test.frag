#version 450
#extension GL_ARB_separate_shader_objects : enable

#define SPACE_PARTITIONING 2
#define SPACE_PARTITIONING_LEAF 4

#define INFINITY 100000
#define EPSILON 0.00001f
#define M_PI 3.14159265

#define DEBUG

const float luminance_stepsize = 0.05;
const float SHADOWRANGE = 3;
const vec2 shadow_stepsize = vec2(0.05, SHADOWRANGE);

//const vec2 stepsize_limit = vec2(0.005, 0.05);
const float min_stepsize = 0.0005;
//const float fixedstepsize = 0.01;
const float STEPSIZE_SHADOW = 0.05;
const float photonrange = 0.003f;
const float earlyterminationlimit = 0.01f;

const float maxAbsorption = 40000;
const float maxSpecular = 20000;

layout(location = 0) out vec4 outColor;

layout(location = 0) in vec3 fragColor;
layout(location = 1) smooth in vec3 worldpos;
layout(location = 2) smooth in vec3 vertnormal;

#define SEGMENT_BIT 1

struct TransferSettings
{
    vec4 roptions;
    vec4 goptions;
    vec4 boptions;
    vec4 minvalues;  //position.xzy; density
    vec4 maxvalues;  //position.xzy; density
    ivec4 options;
};

layout(std140, set = 1, binding = 0) readonly uniform param_block {
    vec4 campos;
    ivec4 options;
    TransferSettings transfer;
    vec4 raysettings;  //x: step distance, (y,z): steplimit
}
params;

struct InnerNode
{
    int nodes[SPACE_PARTITIONING * SPACE_PARTITIONING * SPACE_PARTITIONING];
};

struct LeafNode
{
    int data[SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF * 2];
    //uint material[SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF];
    //SphericalHarmonics lighting[8];
    uvec4 lightingData;
    vec4 position;
};

layout(std430, set = 1, binding = 1) readonly buffer InnerVolumeBlock {
    ivec4 dim;  //dim.xyz, starting index: 0->none, (+)->inner node, (-)->leafnode
    vec4 size;
    vec4 contentsize;
    InnerNode blocks[];
}
innervolume;

layout(std430, set = 1, binding = 2) readonly buffer LeafVolumeBlock {
    LeafNode voxels[];
}
leafvolume;

struct PointLight
{
    vec4 pos;
    vec4 color;
};

layout(std430, set = 1, binding = 3) readonly buffer LightBlock {
    uvec4 config;
    PointLight data[];
}
lights;

struct MaterialData
{
    vec3 albedo;    // or absorption in volume
    vec3 specular;  //or scattering in volume
    bool solid;
};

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
    vec4 volumedata;
    //uint material;
    MaterialData materialData;
    vec3 luminance;
    vec3 gradient;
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
    // vec3 voxelsize = innervolume.size.xyz / innervolume.dim.xyz;
    vec3 size = innervolume.contentsize.xyz;
    org /= size;
    dir = dir / size;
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

bool GetRayState(vec3 origin, vec3 dir, float near, float far, out RayState state) {
    origin += dir * near;
    float maxdistance = far - near;
    state.dir = dir;
    vec2 hit;
    bool ret = cube(origin, dir, hit.x, hit.y);
    hit.y = min(hit.y, maxdistance);
    hit.x = min(max(0, hit.x), hit.y);
    origin += dir * hit.x;
    state.range = hit.y - hit.x;
    state.pos = origin;  //min(max(origin, vec3(0)), innervolume.size.xyz-EPSILON);
    state.node = innervolume.dim.w;
    state.volumedata = vec4(0);
    state.materialData = MaterialData(vec3(0), vec3(0), false);
    state.gradient = vec3(0, 0, 0);
    state.distance = 0;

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

float EstimateDistance(vec3 spaceposa, vec3 spaceposb, vec3 voxelsize, const RayState state,
                       vec2 steplimit) {
    /*if (state.pos.x > 0.5) return steplimit.x;
	else return steplimit.y;*/
    // vec3 dists = vec3(
    //   (state.dir.x > 0) ? (spaceposb.x - voxelsize.x - state.pos.x) : (state.pos.x - spaceposa.x),
    //   (state.dir.y > 0) ? (spaceposb.y - voxelsize.y - state.pos.y) : (state.pos.y - spaceposa.y),
    //   (state.dir.z > 0) ? (spaceposb.z - voxelsize.z - state.pos.z) : (state.pos.z - spaceposa.z));
    // float s = clamp(min(dists), steplimit.x, steplimit.y);
    // s = max(fixedstepsize, floor(s/fixedstepsize)*fixedstepsize);
    float s = params.raysettings.x;
    return min(s, state.range);
    //return min(steplimit.x, state.range);
}

vec4 SampleVolume(vec3 pos, inout int node, inout vec3 spacepos,
                  inout vec3 spacesize)  //return steps distance
{
    // return pos.y * pos.x * pos.z * 500;
    // if (inside(pos, vec3(0.375), vec3(0.5)))
    //     return 500;
    // else
    //     return 0;
    if (!inside(pos, spacepos, spacepos + spacesize)) {
        spacesize = innervolume.size.xyz;
        spacepos = vec3(0);
        node = innervolume.dim.w;  //starting node
        while (node > 0) {         //existing inner node (not leaf, not nullptr)
            ivec3 intCoord = ivec3(SPACE_PARTITIONING * (pos - spacepos) / spacesize);
            intCoord = min(ivec3(SPACE_PARTITIONING - 1), max(intCoord, ivec3(0)));
            node = innervolume.blocks[node - 1]
                     .nodes[intCoord.z * SPACE_PARTITIONING * SPACE_PARTITIONING
                            + intCoord.y * SPACE_PARTITIONING + intCoord.x];
            spacesize /= SPACE_PARTITIONING;
            spacepos += spacesize * intCoord;
        }
    }
    if (node == 0) {  //empty space
        //distance = EstimatePushDistance(spacepos, spacepos+spacesize, state, steplimit);
        return vec4(0);
    }
    else {
        int lnode = -node - 1;
        ivec3 intCoord = ivec3(SPACE_PARTITIONING_LEAF * ((pos - spacepos) / spacesize));
        //ivec3 intCoord = ivec3(1);
        intCoord = min(ivec3(SPACE_PARTITIONING_LEAF - 1), max(intCoord, ivec3(0)));
        uint index = intCoord.z * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF
                     + intCoord.y * SPACE_PARTITIONING_LEAF + intCoord.x;
        int datax = leafvolume.voxels[lnode].data[2 * index];
        int datay = leafvolume.voxels[lnode].data[2 * index + 1];

        const uint vBitCount = 16;
        const uint vMask = (1 << vBitCount) - 1;
        float r = (datay & vMask) / float((vMask));
        float g = ((datay >> vBitCount) & vMask) / float((vMask));
        float b = (datax & vMask) / float((vMask));
        float a = ((datax >> vBitCount) & vMask) / float((vMask));
        return vec4(r, g, b, a);
    }
}

bool GetSegmentationMask(vec3 pos) {
    if ((params.transfer.options.x & SEGMENT_BIT) > 0)
        return inside(pos, params.transfer.minvalues.xyz, params.transfer.maxvalues.xyz);
    return true;
}

bool GetSegmentationMask(float density) {
    if ((params.transfer.options.x & SEGMENT_BIT) > 0)
        return density > params.transfer.minvalues.w && density < params.transfer.maxvalues.w;
    return true;
}

void ReconstructVolume(inout RayState state, vec2 steplimit) {
    // vec3 voxelsize = innervolume.size.xyz / innervolume.dim.xyz;
    vec3 voxelsize = innervolume.size.xyz / innervolume.dim.xyz;
    state.distance = params.raysettings.x;
    state.volumedata = vec4(0);
    state.gradient = vec3(0, 0, 0);
    //return;
    if (!GetSegmentationMask(state.pos))
        return;

    if (inside(state.pos, -voxelsize / 2, innervolume.size.xyz + voxelsize / 2)) {
#ifdef DEBUG
        state.testdata.y = state.testdata.y + 1;
#endif
        //state.distance = fixedstepsize;

        vec3 uvs = state.pos / voxelsize - vec3(0.5f);

        vec3 samplepos = floor(uvs) + vec3(0.5f);
        uvs -= floor(uvs);

        vec4 c000 =
          SampleVolume(samplepos * voxelsize, state.node, state.spacepos, state.spacesize);

        //state.density = isLeaf(state.node) ? 1 : 0;
        //state.distance = min(fixedstepsize, state.range);
        //return;

        vec3 sb = state.spacepos + state.spacesize;
        //state.distance = min(fixedstepsize, state.range); //EstimateDistance(state.spacepos, sb, voxelsize, state, steplimit);
        //TODO remove 'true ||' after testing
        vec3 p = (samplepos + vec3(1, 1, 1)) * voxelsize;
        if (p.x >= sb.x || p.y >= sb.y || p.z >= sb.z
            || isLeaf(state.node)) {  //only interpolate if the other samples might be different

#ifdef DEBUG
            state.testdata.z = state.testdata.z + 1;
#endif
            //state.density = c000 + 1;
            //state.distance = min(fixedstepsize, state.range);
            //return;
            state.distance = min(params.raysettings.x, state.range);
            int node = state.node;
            vec3 spacepos = state.spacepos;
            vec3 spacesize = state.spacesize;
            float distance;
            vec4 c001 =
              SampleVolume((samplepos + vec3(0, 0, 1)) * voxelsize, node, spacepos, spacesize);
            vec4 c010 =
              SampleVolume((samplepos + vec3(0, 1, 0)) * voxelsize, node, spacepos, spacesize);
            vec4 c011 =
              SampleVolume((samplepos + vec3(0, 1, 1)) * voxelsize, node, spacepos, spacesize);
            vec4 c100 =
              SampleVolume((samplepos + vec3(1, 0, 0)) * voxelsize, node, spacepos, spacesize);
            vec4 c101 =
              SampleVolume((samplepos + vec3(1, 0, 1)) * voxelsize, node, spacepos, spacesize);
            vec4 c110 =
              SampleVolume((samplepos + vec3(1, 1, 0)) * voxelsize, node, spacepos, spacesize);
            vec4 c111 =
              SampleVolume((samplepos + vec3(1, 1, 1)) * voxelsize, node, spacepos, spacesize);

            const float x = uvs.x;
            const float y = uvs.y;
            const float z = uvs.z;
            state.gradient =
              vec3(-c000.w * (-y + 1) * (-z + 1) - c001.w * z * (-y + 1) - c010.w * y * (-z + 1)
                     - c011.w * y * z + c100.w * (-y + 1) * (-z + 1) + c101.w * z * (-y + 1)
                     + c110.w * y * (-z + 1) + c111.w * y * z,
                   -c000.w * (-x + 1) * (-z + 1) - c001.w * z * (-x + 1)
                     + c010.w * (-x + 1) * (-z + 1) + c011.w * z * (-x + 1) - c100.w * x * (-z + 1)
                     - c101.w * x * z + c110.w * x * (-z + 1) + c111.w * x * z,
                   -c000.w * (-x + 1) * (-y + 1) + c001.w * (-x + 1) * (-y + 1)
                     - c010.w * y * (-x + 1) + c011.w * y * (-x + 1) - c100.w * x * (-y + 1)
                     + c101.w * x * (-y + 1) - c110.w * x * y + c111.w * x * y)
              / voxelsize;

            vec4 c00 = c000 * (1.0 - uvs.x) + c100 * uvs.x;
            vec4 c01 = c001 * (1.0 - uvs.x) + c101 * uvs.x;
            vec4 c10 = c010 * (1.0 - uvs.x) + c110 * uvs.x;
            vec4 c11 = c011 * (1.0 - uvs.x) + c111 * uvs.x;

            vec4 c0 = c00 * (1.0 - uvs.y) + c10 * uvs.y;
            vec4 c1 = c01 * (1.0 - uvs.y) + c11 * uvs.y;

            state.volumedata = c0 * (1.0 - uvs.z) + c1 * uvs.z;

            // state.density = c000 * (1.0 - uvs.x) + c100 * uvs.x;

            // state.density = c100;

            // state.density = uvs.x * 500;

            // c000 * (1-x)*(1-y)*(1-z)
            // c001 * (1-x)*(1-y)*z
            // c010 * (1-x)*y*(1-z)
            // c011 * (1-x)*y*z
            // c100 * x*(1-y)*(1-z)
            // c101 * x*(1-y)*z
            // c110 * x*y*(1-z)
            // c111 * x*y*z
            //ddensity/dx = -c000*(1-y)*(1-z) - c001*(1-y)*z - c010*y*(1-z) - c011*y*z + c100*(1-y)*(1-z) + c101*(1-y)*z + c110*y*(1-z) + c111*y*z
            //ddensity/dy = -c000*(1-x)*(1-z) - c001*(1-x)*z + c010*(1-x)*(1-z) + c011*(1-x)*z - c100*x*(1-z) - c101*x*z + c110*x*(1-z) + c111*x*z
            //ddensity/dz = -c000*(1-x)*(1-y) + c001*(1-x)*(1-y) - c010*(1-x)*y + c011*(x-1)*y * c100*x*(1-y) + c101*x*(1-y) - c110*x*y + c111*x*y
        }
        else {
            //state.density = 0;
            //state.distance = min(fixedstepsize, state.range);
            //return;
            state.volumedata = c000;
            state.gradient = vec3(0, 0, 0);
            state.distance =
              min(EstimateDistance(state.spacepos, sb, voxelsize, state, steplimit), state.range);
        }
    }
}

void ReconstructVolumeLowQuality(inout RayState state, vec2 steplimit) {
    vec3 voxelsize = innervolume.size.xyz / innervolume.dim.xyz;
    state.distance = params.raysettings.x;
    state.volumedata = vec4(0);
    state.gradient = vec3(0, 0, 0);
    // vec3 uvs = state.pos;
    // uvs /= voxelsize;
    // uvs += vec3(0.5f);
    // uvs -= floor(uvs);
    vec3 pos = state.pos;
    if (inside(pos, vec3(0), innervolume.size.xyz)) {
        state.volumedata = SampleVolume(pos, state.node, state.spacepos, state.spacesize);
    }
    else
        state.volumedata = vec4(0);
}

float showvalueTransfer(float x, float a, float d) {
    return 1 / ((x - a) * (x - a) / d + 1);
}

vec3 lerp(vec3 a, vec3 b, float f) {
    return (b - a) * f + a;
}

//color is in range [0,1] for all components
MaterialData ToMaterial(vec3 color, float opacity) {
    MaterialData ret;
    const float width = 0.01f;
    float value = -log(1 - opacity) / width;
    ret.specular = color;
    ret.albedo = vec3(1) - ret.specular;
    ret.solid = value >= INFINITY;
    if (ret.solid) {
        ret.specular = vec3(0);
        ret.albedo = color;
    }
    else {
        ret.specular *= value;
        ret.albedo *= value;
    }
    return ret;
}

MaterialData Transfer(float density, float gradientMagnitude) {
    if (!GetSegmentationMask(density))
        return MaterialData(vec3(0), vec3(0), false);
    vec3 color = lerp(vec3(0.7, 0.6, 0.4), vec3(0.9, 0.8, 0.7), density / 500.f);
    float opacity = 0;
    if (density > params.transfer.roptions.x - params.transfer.roptions.y
        && density < params.transfer.roptions.x + params.transfer.roptions.y) {
        opacity = max(params.transfer.roptions.z, opacity);
        color = vec3(0.7, 0.7, 0.0);
    }

    if (density > params.transfer.goptions.x - params.transfer.goptions.y
        && density < params.transfer.goptions.x + params.transfer.goptions.y) {
        opacity = max(params.transfer.goptions.z, opacity);
        color = vec3(1.0, 0.0, 0.0);
    }

    if (density > params.transfer.boptions.x - params.transfer.boptions.y
        && density < params.transfer.boptions.x + params.transfer.boptions.y) {
        opacity = max(params.transfer.boptions.z, opacity);
        color = vec3(1.0, 1.0, 1.0);
    }

    MaterialData ret = ToMaterial(color, opacity);
    return ret;
}

MaterialData ChannelsToOpacity(vec4 rgba) {
    // rgba = rgba * rgba * rgba * rgba * rgba;
    rgba = (exp(rgba) - 1) / (exp(1) - 1);
    // rgba = rgba * rgba * rgba * rgba;
    rgba = pow(rgba * (1 << 4), vec4(4));
    // rgba = (exp(rgba) - 1) / (exp(1) - 1);
    // rgba = (exp(rgba) - 1) / (exp(1) - 1);
    MaterialData ret;
    ret.solid = false;
    vec3 mask =
      vec3(params.transfer.roptions.w, params.transfer.goptions.w, params.transfer.boptions.w);
    ret.albedo = maxAbsorption * rgba.xyz * rgba.w * mask;
    ret.specular = maxSpecular * rgba.xyz * rgba.w * mask;
    return ret;
}

MaterialData Transfer(vec4 volumedata, float gradientMagnitude) {
    // return ToMaterial(volumedata.xzy, volumedata.w);
    return ChannelsToOpacity(volumedata);
}

vec3 getScattering(const MaterialData material) {
    return material.specular.xyz;
}

vec3 getAbsorption(const MaterialData material) {
    return material.albedo.xyz;
}

bool isSolid(const MaterialData mat) {
    return mat.solid;
}

vec3 getExtinction(const MaterialData material) {
    return getScattering(material) + getAbsorption(material);
}

float GradientMagnitude(vec3 aGradient) {
    return dot(aGradient, aGradient);
}

bool StepState(inout RayState state, vec2 steplimit) {
#ifdef DEBUG
    state.testdata.x = state.testdata.x + 1;
#endif

#ifdef DEBUG
    if (params.options.x == 1)
        ReconstructVolumeLowQuality(state, steplimit);
    else
#endif
        ReconstructVolume(state, steplimit);
    //state.material = Transfer(state.density);
    state.materialData = Transfer(state.volumedata, GradientMagnitude(state.gradient));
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
    state.materialData = Transfer(state.volumedata, GradientMagnitude(state.gradient));
    //PushPosition(state.pos, state.dir, state.distance, spacepos, spacesize);
    state.pos = state.pos + state.dir * state.distance;

    bool ret = state.range > 0;
    state.range -= state.distance;
    state.lastlight += state.distance;
    return ret;
}

vec3 getTransmittance(vec3 pos, vec3 dir, float range, bool solid_last) {
#ifdef DEBUG
    if (params.options.z == 1)
        return vec3(1);
#endif
    // if (pos.x > 0.25 && pos.x < 0.75 && pos.y > 0.25 && pos.y < 0.75)
    //     return vec3(1);
    // else
    //     return vec3(0);
    vec3 trans = vec3(1.0);
    bool solid = false;
    RayState rayState;
    if (GetRayState(pos, dir, 0, range, rayState)) {
        while (!solid && StepStateLowQuality(rayState, shadow_stepsize)) {
            if (rayState.volumedata.w == 0)
                continue;
            const MaterialData m = rayState.materialData;
            solid = isSolid(m);
            trans =
              solid && !solid_last ? vec3(0) : trans * exp(-getExtinction(m) * rayState.distance);
            solid_last = solid;
        }
    }
    return trans;
}

// Returns the light distance attenuation
float distanceAttenuation(float distance) {  //TODO: this might not be physically correct
    float lightMaxRadius = 3.0;
    float linAtt = clamp((lightMaxRadius - distance) / lightMaxRadius, 0.0, 1.0);
    linAtt *= linAtt;  // some "fake artistic" attenuation
    return linAtt / (distance * distance);
}

vec3 collectLight(vec3 pos, vec3 gradient) {
    vec3 S = vec3(0);
    for (int i = 0; i < lights.config.x; ++i) {
        vec3 Ldir = normalize(lights.data[i].pos.xyz - pos);
        vec3 shadow = getTransmittance(
          pos, Ldir, min(SHADOWRANGE, length(lights.data[i].pos.xyz - pos)), false);
        float Ldist = length(lights.data[i].pos.xyz - pos);
        float Lattenuation = distanceAttenuation(Ldist);
        // float gradlen = length(gradient);
        // float cos_term = 0;
        // if (gradlen > 0.001)
        //     cos_term = clamp(dot(Ldir, -gradient / gradlen), 0, 1);
        float cos_term = 1;

        S += lights.data[i].color.xyz * Lattenuation * shadow * cos_term;
    }
    return S;
}

vec3 collectLightSurface(vec3 pos, vec3 normal) {
    vec3 S = vec3(0);
    for (int i = 0; i < lights.config.x; ++i) {
        vec3 Ldir = normalize(lights.data[i].pos.xyz - pos);
        vec3 shadow = vec3(0);
        float cos_term = clamp(dot(Ldir, normal), 0, 1);
        if (cos_term > 0) {
            shadow = getTransmittance(
              pos, Ldir, min(SHADOWRANGE, length(lights.data[i].pos.xyz - pos)), false);
            //shadow = vec3(1);
        }
        float Ldist = length(lights.data[i].pos.xyz - pos);
        float Lattenuation = distanceAttenuation(Ldist);

        S += lights.data[i].color.xyz * Lattenuation * shadow * cos_term;
    }
    return S;
}

void integrate(inout RayState rayState, out vec3 transmittance, out vec3 scatteredLuminance) {
    //mat = materials.data[rayState.material];
    vec3 sampleExtinction = max(vec3(0.0000000001), getExtinction(rayState.materialData));
    vec3 scattering = getScattering(rayState.materialData);
    //vec3 sampleExtinction = getExtinction(rayState.materialData);

    vec3 S = vec3(0);
    //scatteredLuminance = vec3(0);
    if (rayState.lastlight >= luminance_stepsize && dot(scattering, scattering) > 0) {
        S = collectLight(rayState.pos, rayState.gradient);
        //S = collectLightSurface(rayState.pos, rayState.normal) * getScattering(mat);
        //S = vec3(rayState.lastlight/luminance_stepsize,1,0);
        //scatteredLuminance = vec3(0,0,0.01);
        rayState.luminance = S;
        rayState.lastlight = 0;
    }
    else {
        S = rayState.luminance;
    }
    // SphericalHarmonics sh;
    // getLighting(sh, rayState.pos - rayState.dir * rayState.distance, rayState.pos,
    //             -rayState.node - 1);
    // S += sh.constant.xyz;
    //S *= rayState.distance;
    //scatteredLuminance = (S - S * exp(-sampleExtinction * rayState.distance)) / sampleExtinction;
    //scatteredLuminance += sh.constant.xyz;
    //scatteredLuminance = S*rayState.distance;
    scatteredLuminance = S * (1.f - exp(-scattering * rayState.distance));

    transmittance = exp(-sampleExtinction * rayState.distance);
}

void main() {
    Ray r;
    r.o = vec3(params.campos);
    r.d = normalize(worldpos - r.o);

    vec3 color = vec3(0.0, 0.0, 0.0);

    vec3 scatteredLuminance = vec3(0.0, 0.0, 0.0);
    vec3 transmittance = vec3(1.0);

    RayState rayState;

    vec3 intersection = worldpos;
    MaterialData surfacematerial;
    surfacematerial.albedo = fragColor;
    vec3 surfacenormal = vertnormal;

    if (GetRayState(r.o, r.d, 0, length(worldpos - r.o), rayState)) {
        while (max(transmittance) > earlyterminationlimit
               && StepState(rayState, params.raysettings.yz)) {
            if (rayState.volumedata.w == 0)
                continue;
            // if (dot(rayState.materialData.albedo, rayState.materialData.albedo)
            //         + dot(rayState.materialData.specular, rayState.materialData.specular)
            //       < EPSILON
            //     && !isSolid(rayState.materialData))
            //     continue;

            vec3 tr;
            vec3 sl;
            integrate(rayState, tr, sl);
            if (isSolid(rayState.materialData)) {
                intersection = rayState.pos;
                surfacematerial = rayState.materialData;
                //surfacenormal = getSurfaceNormal(intersection, r.d);
                surfacenormal = normalize(-rayState.gradient);
                break;
            }
            else {
                //scatteredLuminance += vec3(0,0.005f,0);
#ifdef DEBUG
                // if (params.options.y == 1) {
                //     vec3 photons_energy = vec3(1);
                //     FindPhoton(rayState.pos, photonrange, traced.offsets.y, photons_energy);
                //     sl += photons_energy;
                // }
#endif
                //sl += sh.constant.xyz;
                //if (params.options.z == 1)
                scatteredLuminance += transmittance * sl;
                //scatteredLuminance = scatteredLuminance*transmittance + sl;
                //else
                //scatteredLuminance += sl;
                transmittance *= tr;
            }
        }
        if (max(transmittance) <= earlyterminationlimit)
            transmittance = vec3(0);
#ifdef DEBUG
        if (params.options.w == 1) {
            outColor = vec4(vec3(0.01) * rayState.testdata.xyz, 1);
            return;
        }
#endif
        color = transmittance * color + scatteredLuminance;
    }

    //outColor = vec4(fragColor, 1.0);

    //Material m = materials.data[surfacematerial];
    vec3 color2 = collectLightSurface(intersection, surfacenormal);

    color2 *= surfacematerial.albedo.xyz;  //albedo is applied to surface photons here

#ifdef DEBUG
    // if (params.options.y == 1) {
    //     vec3 photons_energy = vec3(0);
    //     FindPhoton(intersection, photonrange, 0, photons_energy);
    //     color2 += photons_energy;
    // }
#endif

    color2 *= transmittance;

    outColor = vec4(pow(color + color2, vec3(1.0 / 2.2)), 1.0);  // simple linera to gamma
    //fragcolor = vec4(lights.data[0].pos, 1);
}