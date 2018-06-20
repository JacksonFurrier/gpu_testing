#version 450


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

//#define NHIST 2
//const int NITER = 3;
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

in vec4 gl_FragCoord;

layout(std430) struct TransferSettings {
	vec4 options;
};

layout(std140, set = 0, binding = 0) readonly buffer param_block {
	vec4 light_pos;
	vec4 light_color;
	mat4 model;
	mat4 view_projection;
	vec4 campos;
	ivec4 options;
	TransferSettings transfer;
} params;

layout(std430) struct SphericalHarmonics {
	vec4 constant;                  //TODO: use vec3
	vec4 coefficients[9];
};

layout(std430) struct InnerNode {
	int nodes[SPACE_PARTITIONING*SPACE_PARTITIONING*SPACE_PARTITIONING];
};

layout(std430) struct LeafNode {
	float density[SPACE_PARTITIONING_LEAF*SPACE_PARTITIONING_LEAF*SPACE_PARTITIONING_LEAF];
	uint material[SPACE_PARTITIONING_LEAF*SPACE_PARTITIONING_LEAF*SPACE_PARTITIONING_LEAF];
	//SphericalHarmonics lighting[8];
	uvec4 lightingData;
	vec4 position;
};

layout(std430, set = 0, binding = 1) readonly buffer InnerVolumeBlock {
	ivec4 dim;		//dim.xyz, starting index: 0->none, (+)->inner node, (-)->leafnode
	vec4 size;
	InnerNode blocks[];
} innervolume;

layout(std430, set = 0, binding = 2) readonly buffer LeafVolumeBlock {
	LeafNode voxels[];
} leafvolume;

struct PointLight {
	vec4 pos;
	vec4 color;
};

layout(std430, set = 0, binding = 3) readonly buffer LightBlock {
	uvec4 config;
	PointLight data[];
} lights;

layout(std430) struct TracedPhoton {
	ivec4 data;
	vec4 energy;
	vec4 position;
	vec4 direction;
	vec4 surface;
	vec4 domainMin;
	vec4 domainMax;
};

layout(std430, set = 0, binding = 4) readonly buffer TracedBlock {
	ivec4 offsets;
	TracedPhoton data[];
} traced;

layout(std430) struct Material {
	//float roughness;
    vec4 albedo;
    vec4 specular;
};

layout(std430, set = 0, binding = 5) readonly buffer MaterialBlock {
	Material data[];
} materials;

layout(std430) struct IrradianceCacheEntry {
	vec4 pos;
	SphericalHarmonics sh;
};

layout(std430, set = 0, binding = 6) readonly buffer IrradianceCacheBlock {
	IrradianceCacheEntry entries[];
} irradiance;


layout(location = 0) out vec4 fragcolor;

layout(location = 0) in vec3 vertcolor;
layout(location = 1) smooth in vec3 worldpos;
layout(location = 2) in vec3 vertnormal;
layout(location = 3) in flat uint in_material;



//int lastleaf = -1;
//vec3 lastposa = vec3(0);
//vec3 lastposb = vec3(0);
//vec3 lastscale = vec3(1);

float lerp(float a, float b, float f ) {return (b-a)*f + a;}

struct RayState {
	float lastlight;	//distance to last light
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
	uvec4 testdata;	//stepcount; reconstruct; interpolation count
#endif
};

uvec3 getSign(vec3 invDir) {
	uvec3 sign;
	sign.x = (invDir.x < 0) ? 1 : 0;
	sign.y = (invDir.y < 0) ? 1 : 0;
	sign.z = (invDir.z < 0) ? 1 : 0;
	return sign;
}

bool cube(vec3 org, vec3 dir, out float near, out float far)	
{
	vec3 voxelsize = innervolume.size.xyz / innervolume.dim.xyz;
	org /= innervolume.size.xyz-voxelsize;
	dir = normalize(dir/(innervolume.size.xyz-voxelsize));
	//org /= SCALE;
	//dir /= SCALE;
	// compute intersection of ray with all six bbox planes
	vec3 invR = 1.0/dir;
	vec3 tbot = invR * (0.0f - org);
	vec3 ttop = invR * (1.0f - org);
	
	// re-order intersections to find smallest and largest on each axis
	vec3 tmin = min (ttop, tbot);
	vec3 tmax = max (ttop, tbot);
	
	// find the largest tmin and the smallest tmax
	vec2 t0 = max(tmin.xx, tmin.yz);
	near = max(t0.x, t0.y);
	t0 = min(tmax.xx, tmax.yz);
	far = min(t0.x, t0.y);

	// check for hit
	near = near < 0 ? 0 : near;
	return near < far;// && far > 0.0;
}


SphericalHarmonics interpolate(vec3 start, vec3 end, uvec3 cachesize, uint cacheoffset, vec4 leafpos)			//using Trilinear interpolation
{
	start = (start-leafpos.xyz) / leafpos.w;
	end = (end-leafpos.xyz) / leafpos.w;


	vec3 uvs = max(vec3(0), min((start+end)/2, vec3(1)));
	uvec3 pos = uvec3(uvs*(cachesize-1));
	uvs = (uvs - vec3(pos)/vec3(cachesize-1)) * vec3(cachesize-1);
	


	vec4 c000 = irradiance.entries[cacheoffset + pos.x*cachesize.y*cachesize.z + pos.y*cachesize.z + pos.z].sh.constant;
	vec4 c001 = irradiance.entries[cacheoffset + pos.x*cachesize.y*cachesize.z + pos.y*cachesize.z + (pos.z+1)].sh.constant;
	vec4 c010 = irradiance.entries[cacheoffset + pos.x*cachesize.y*cachesize.z + (pos.y+1)*cachesize.z + pos.z].sh.constant;
	vec4 c011 = irradiance.entries[cacheoffset + pos.x*cachesize.y*cachesize.z + (pos.y+1)*cachesize.z + (pos.z+1)].sh.constant;
	vec4 c100 = irradiance.entries[cacheoffset + (pos.x+1)*cachesize.y*cachesize.z + pos.y*cachesize.z + pos.z].sh.constant;
	vec4 c101 = irradiance.entries[cacheoffset + (pos.x+1)*cachesize.y*cachesize.z + pos.y*cachesize.z + (pos.z+1)].sh.constant;
	vec4 c110 = irradiance.entries[cacheoffset + (pos.x+1)*cachesize.y*cachesize.z + (pos.y+1)*cachesize.z + pos.z].sh.constant;
	vec4 c111 = irradiance.entries[cacheoffset + (pos.x+1)*cachesize.y*cachesize.z + (pos.y+1)*cachesize.z + (pos.z+1)].sh.constant;

	vec4 c00 = c000*(1.0-uvs.x) + c100*uvs.x;
	vec4 c01 = c001*(1.0-uvs.x) + c101*uvs.x;
	vec4 c10 = c010*(1.0-uvs.x) + c110*uvs.x;
	vec4 c11 = c011*(1.0-uvs.x) + c111*uvs.x;

	vec4 c0 = c00 * (1.0-uvs.y) + c10 * uvs.y;
	vec4 c1 = c01 * (1.0-uvs.y) + c11 * uvs.y;

	SphericalHarmonics ret;
	ret.constant = c0 * (1.0-uvs.z) + c1*uvs.z;


	//x = (uvs*(1-t)+uvs2*t)
	/*float t = 0;
	ret.constant =
	  c000 * (1.0-((uvs*(1-t)+uvs2*t)).x) * (1.0-(uvs*(1-t)+uvs2*t).y)	* (1.0-(uvs*(1-t)+uvs2*t).z)
	+ c100 * (uvs*(1-t)+uvs2*t).x		 * (1.0-(uvs*(1-t)+uvs2*t).y)	* (1.0-(uvs*(1-t)+uvs2*t).z) 
	+ c010 * (1.0-(uvs*(1-t)+uvs2*t).x) * (uvs*(1-t)+uvs2*t).y		* (1.0-(uvs*(1-t)+uvs2*t).z)
	+ c110 * (uvs*(1-t)+uvs2*t).x		 * (uvs*(1-t)+uvs2*t).y		* (1.0-(uvs*(1-t)+uvs2*t).z)
	+ c001 * (1.0-(uvs*(1-t)+uvs2*t).x) * (1.0-(uvs*(1-t)+uvs2*t).y)	* (uvs*(1-t)+uvs2*t).z
	+ c101 * (uvs*(1-t)+uvs2*t).x		 * (1.0-(uvs*(1-t)+uvs2*t).y)	* (uvs*(1-t)+uvs2*t).z
	+ c011 * (1.0-(uvs*(1-t)+uvs2*t).x) * (uvs*(1-t)+uvs2*t).y		* (uvs*(1-t)+uvs2*t).z
	+ c111 * (uvs*(1-t)+uvs2*t).x		 * (uvs*(1-t)+uvs2*t).y		* (uvs*(1-t)+uvs2*t).z;*/

	
	//ret.constant = c0;

	//ret.constant.xyz = end; //uvs*leafpos.w + irradiance.entries[cacheoffset + pos.x*cachesize.y*cachesize.z + pos.y*cachesize.z + pos.z].pos.xyz;

	//ret.constant.z = lerp(0.2f,0.7f,ret.constant.z);
	//ret.constant.xyz /= 40;


	//ret = irradiance
	//ret.constant /= 2.f*M_PI;		//lambertian brdf: p / pi, where p is the reflectance, applied later as albedo / transmittance

	return ret;
}

void getLighting(out SphericalHarmonics sh, vec3 start, vec3 end, int node)
{
#ifdef DEBUG
	if (params.options.x == 0) {
#endif
	sh = interpolate(start, end, leafvolume.voxels[node].lightingData.xyz, leafvolume.voxels[node].lightingData.w, leafvolume.voxels[node].position);
#ifdef DEBUG
	} else {
		sh.constant = vec4(0);
	}
#endif
}

struct Ray {
	vec3 o;
	vec3 d;
};

// Returns the light distance attenuation
float distanceAttenuation(float distance)
{
    float lightMaxRadius = 3.0;
    float linAtt = clamp((lightMaxRadius-distance)/lightMaxRadius,0.0,1.0);
    linAtt*=linAtt;	// some "fake artistic" attenuation
    return linAtt/(distance*distance);
}

vec3 getScattering(inout Material material) {
	return material.albedo.xyz;
}

vec3 getAbsorption(inout Material material) {
	return material.specular.xyz;
}

bool isSolid(inout Material material)
{
	return material.albedo.w > 0;
}

vec3 getExtinction(inout Material material) {
	return getScattering(material) + getAbsorption(material);
}

bool GetRayState(vec3 origin, vec3 dir, float near, float far, inout RayState state) {
	origin += dir*near;
	float maxdistance = far-near;
	//origin = origin; //innervolume.dim.xyz*origin/innervolume.size.xyz;
	//dir = dir; //innervolume.dim.xyz*dir/innervolume.size.xyz;
	//float d = length(dir);
	//dir /= d;
	//maxdistance *= d;
	//bool ret = cube(origin, dir, near, far);
	state.dir = dir;
	//state.invDir = 1.f / state.dir;
	//state.dirSign = getSign(state.invDir);
	//vec3 box[2] = {vec3(0), innervolume.size.xyz};
	//vec2 hit = Ray_AABBIntersection(box, origin, state.invDir, maxdistance, state.dirSign);
	vec2 hit;
	bool ret = cube(origin, dir, hit.x, hit.y);
	hit.y = min(hit.y, maxdistance);
	hit.x = min(max(0, hit.x), hit.y);
	origin += dir*hit.x;
	state.range = hit.y-hit.x;
	state.pos = origin; //min(max(origin, vec3(0)), innervolume.size.xyz-EPSILON);
	state.node = innervolume.dim.w;
	//org /= innervolume.size.xyz;
	//dir = normalize(dir/innervolume.size.xyz);
	state.luminance = vec3(0);	//TODO: calc luminance
	state.lastlight = INFINITY;
	state.spacepos = vec3(0);
	state.spacesize = vec3(0);
#ifdef DEBUG
	state.testdata = uvec4(0);
#endif
	return ret;
}

vec3 PushPosition(vec3 last, vec3 dir, float dist, vec3 origin, vec3 size)
{
	return last + dir*dist;
}

float min(vec3 v) {
	return min(min(v.x,v.y),v.z);
} 

float max(vec3 v) {
	return max(max(v.x,v.y),v.z);
} 

float EstimateDistance(vec3 spaceposa, vec3 spaceposb, vec3 voxelsize, inout RayState state, vec2 steplimit)
{
	/*if (state.pos.x > 0.5) return steplimit.x;
	else return steplimit.y;*/
	vec3 dists = vec3(
			(state.dir.x > 0) ? (spaceposb.x-voxelsize.x-state.pos.x) : (state.pos.x-spaceposa.x),
			(state.dir.y > 0) ? (spaceposb.y-voxelsize.y-state.pos.y) : (state.pos.y-spaceposa.y),
			(state.dir.z > 0) ? (spaceposb.z-voxelsize.z-state.pos.z) : (state.pos.z-spaceposa.z)
		);
	float s = clamp(
		min(dists),
		steplimit.x,
		steplimit.y
	);
	//s = max(fixedstepsize, floor(s/fixedstepsize)*fixedstepsize);
	//float s = fixedstepsize;
	return  min(s, state.range);
	//return min(steplimit.x, state.range);
}

bool inside(vec3 pos, vec3 a, vec3 b)
{
	return pos.x >= a.x && pos.x < b.x &&
		pos.y >= a.y && pos.y < b.y &&
		pos.z >= a.z && pos.z < b.z;
}

float SampleVolume(vec3 pos, inout int node, inout vec3 spacepos, inout vec3 spacesize)	//return steps distance
{

	if (!inside(pos, spacepos, spacepos+spacesize)) {
		spacesize = innervolume.size.xyz;
		spacepos = vec3(0);
		node = innervolume.dim.w;		//starting node
		while (node > 0) {		//existing inner node (not leaf, not nullptr)
			uvec3 intCoord = uvec3(SPACE_PARTITIONING * (pos-spacepos) / spacesize);
			intCoord = min(uvec3(SPACE_PARTITIONING-1), max(intCoord, uvec3(0)));
			node = innervolume.blocks[node-1].nodes[intCoord.z * SPACE_PARTITIONING * SPACE_PARTITIONING + intCoord.y * SPACE_PARTITIONING + intCoord.x];
			spacesize /= SPACE_PARTITIONING;
			spacepos += spacesize*intCoord;
		}
	}
	if (node == 0) { //empty space
		//distance = EstimatePushDistance(spacepos, spacepos+spacesize, state, steplimit);
		return 0;
	} else {
		int lnode = -node - 1;
		uvec3 intCoord = uvec3(SPACE_PARTITIONING_LEAF*((pos-spacepos) / spacesize));
		//uvec3 intCoord = uvec3(1);
		intCoord = min(uvec3(SPACE_PARTITIONING_LEAF-1), max(intCoord, uvec3(0)));
		float density = leafvolume.voxels[lnode].density[intCoord.z * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF + intCoord.y * SPACE_PARTITIONING_LEAF + intCoord.x];
		//uint material = leafvolume.voxels[lnode].material[intCoord.z * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF + intCoord.y * SPACE_PARTITIONING_LEAF + intCoord.x];
		//density = material == 0 ? 0 : density;
		return density;
	}
}

bool isLeaf(int node) { return node < 0; }

uint Transfer(float density)
{
	return density > params.transfer.options.x && density < params.transfer.options.y
		? 1
		: 0;
}

void ReconstructVolume(inout RayState state, vec2 steplimit)
{
	vec3 voxelsize = innervolume.size.xyz / innervolume.dim.xyz;
	state.distance = fixedstepsize;

	if (inside(state.pos, vec3(0), innervolume.size.xyz-voxelsize)) {


#ifdef DEBUG
		state.testdata.y = state.testdata.y+1;
#endif
		//state.distance = fixedstepsize;
		vec3 uvs = state.pos/voxelsize;
		uvs -= floor(uvs);

		float c000 = SampleVolume(state.pos, state.node, state.spacepos, state.spacesize);

		//state.density = isLeaf(state.node) ? 1 : 0;
		//state.distance = min(fixedstepsize, state.range);
		//return;

		vec3 sb = state.spacepos+state.spacesize;
		//state.distance = min(fixedstepsize, state.range); //EstimateDistance(state.spacepos, sb, voxelsize, state, steplimit);
		vec3 p = state.pos+voxelsize;
		if (p.x >= sb.x || p.y >= sb.y || p.z >= sb.z || isLeaf(state.node)) {			//only interpolate if the other samples might be different


#ifdef DEBUG
			state.testdata.z = state.testdata.z+1;
#endif
			//state.density = c000 + 1;
			//state.distance = min(fixedstepsize, state.range);
			//return;
			state.distance = min(fixedstepsize, state.range);
			int node = state.node;
			vec3 spacepos = state.spacepos;
			vec3 spacesize = state.spacesize;
			float distance;
			float c001 = SampleVolume(state.pos+vec3(0,0,1)*voxelsize, node, spacepos, spacesize);
			float c010 = SampleVolume(state.pos+vec3(0,1,0)*voxelsize, node, spacepos, spacesize);
			float c011 = SampleVolume(state.pos+vec3(0,1,1)*voxelsize, node, spacepos, spacesize);
			float c100 = SampleVolume(state.pos+vec3(1,0,0)*voxelsize, node, spacepos, spacesize);
			float c101 = SampleVolume(state.pos+vec3(1,0,1)*voxelsize, node, spacepos, spacesize);
			float c110 = SampleVolume(state.pos+vec3(1,1,0)*voxelsize, node, spacepos, spacesize);
			float c111 = SampleVolume(state.pos+vec3(1,1,1)*voxelsize, node, spacepos, spacesize);

			state.normal = normalize(-vec3(
				-c000*(1-uvs.y)*(1-uvs.z) - c001*(1-uvs.y)*uvs.z - c010*uvs.y*(1-uvs.z)- c011*uvs.y*uvs.z + c100*(1-uvs.y)*(1-uvs.z) + c101*(1-uvs.y)*uvs.z + c110*uvs.y*(1-uvs.z) + c111*uvs.y*uvs.z,
				-c000*(1-uvs.x)*(1-uvs.z) - c001*(1-uvs.x)*uvs.z + c010*(1-uvs.x)*(1-uvs.z) + c011*(1-uvs.x)*uvs.z - c100*uvs.x*(1-uvs.z) - c101*uvs.x*uvs.z + c110*uvs.x*(1-uvs.z) + c111*uvs.x*uvs.z,
				-c000*(1-uvs.x)*(1-uvs.y) + c001*(1-uvs.x)*(1-uvs.y) - c010*(1-uvs.x)*uvs.y + c011*(1-uvs.x)*uvs.y - c100*uvs.x*(1-uvs.y) + c101*uvs.x*(1-uvs.y) - c110*uvs.x*uvs.y + c111*uvs.x*uvs.y
			));
			

			float c00 = c000*(1.0-uvs.x) + c100*uvs.x;
			float c01 = c001*(1.0-uvs.x) + c101*uvs.x;
			float c10 = c010*(1.0-uvs.x) + c110*uvs.x;
			float c11 = c011*(1.0-uvs.x) + c111*uvs.x;

			float c0 = c00 * (1.0-uvs.y) + c10 * uvs.y;
			float c1 = c01 * (1.0-uvs.y) + c11 * uvs.y;

			state.density = c0 * (1.0-uvs.z) + c1*uvs.z;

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
		} else {
			//state.density = 0;
			//state.distance = min(fixedstepsize, state.range);
			//return;
			state.density = c000;
			state.normal = -state.dir;
			state.distance = min(EstimateDistance(state.spacepos, sb, voxelsize, state, steplimit), state.range);
		}
	}
}

void ReconstructVolumeLowQuality(inout RayState state, vec2 steplimit) {
	vec3 voxelsize = innervolume.size.xyz / (innervolume.dim.xyz-1);
	state.distance = fixedstepsize;
	if (inside(state.pos, vec3(0), innervolume.size.xyz-voxelsize)) {
		state.density = SampleVolume(state.pos, state.node, state.spacepos, state.spacesize);
	} else state.density = 0;
}

bool StepState(inout RayState state, vec2 steplimit) {

#ifdef DEBUG
	state.testdata.x = state.testdata.x+1;
#endif

	ReconstructVolume(state, steplimit);
	state.material = Transfer(state.density);
	state.pos = state.pos + state.dir*state.distance;//PushPosition(state.pos, state.dir, state.distance, spacepos, spacesize);

	bool ret = state.range > 0;
	state.range -= state.distance;
	state.lastlight += state.distance;
	return ret;
}

bool StepStateLowQuality(inout RayState state, vec2 steplimit) {

	ReconstructVolumeLowQuality(state, steplimit);
	state.material = Transfer(state.density);
	state.pos = state.pos + state.dir*state.distance;//PushPosition(state.pos, state.dir, state.distance, spacepos, spacesize);

	bool ret = state.range > 0;
	state.range -= state.distance;
	state.lastlight += state.distance;
	return ret;
}

/*vec3 getSurfaceNormal(vec3 pos, vec3 dir) {
	vec3 normal = pos;
	normal *= innervolume.dim.xyz;
	normal -= ivec3(normal);
	normal -= 0.5f;
	normal -= dir*0.25f;
	normal /= max(max(abs(normal.x),abs(normal.y)), abs(normal.z));
	normal = ivec3(normal);
	return normal; 
}*/








vec3 lerp(vec3 a, vec3 b, float f) {
	return (b-a)*f + a;
}


bool isPhotonValidVolume(TracedPhoton photon, vec3 pos, float r)
{
	return dot(pos-photon.position.xyz, pos-photon.position.xyz) < r*r;
}

float sqLength(vec3 v) {return dot(v,v);}

void FindPhoton(vec3 pos, float r, int startpos, out vec3 energy)
{
	energy = vec3(0);
	int nodestack[25];			//TODO use shared memory
	int stackptr = 0;
	nodestack[stackptr++] = -1;
	int node = startpos;
	while (node >= 0) {
		TracedPhoton photon = traced.data[node];
		if (isPhotonValidVolume(photon, pos, r)) energy += photon.energy.xyz;
		int space = photon.data.w;
		float diff = pos[space] - photon.position[space];
		bool left = photon.data.y != -1 && diff <= r;
		bool right = photon.data.z != -1 && diff >= -r;
		if (left && right) {
			bool leftFirst = diff <= 0;
			node				  = leftFirst ? photon.data.y : photon.data.z;
			nodestack[stackptr++] = leftFirst ? photon.data.z : photon.data.y;
		} else {
			node = left
				? photon.data.y
				: (right
					? photon.data.z
					: nodestack[--stackptr]
				);
		}
	}
	//energy /= (M_PI * r*r);
	if (length(energy) > 0) energy = normalize(energy);
}

vec3 getTransmittance(vec3 pos, vec3 dir, float range, bool solid_last) {
	//if (pos.x > 0.25 && pos.x < 0.75 && pos.y > 0.25 && pos.y < 0.75) return vec3(1);
	//else return vec3(0);
	vec3 trans = vec3(1.0);
	bool solid = false;
	RayState rayState;
	if (GetRayState(pos, dir, 0, range, rayState)) {
		while (!solid && StepStateLowQuality(rayState, shadow_stepsize)) {
			if (rayState.density == 0) continue;
			Material m = materials.data[rayState.material];
			solid = isSolid(m);
			trans = solid && !solid_last ? vec3(0) : trans * exp(-getExtinction(m) * rayState.distance);
			solid_last = solid;
		}
	}
	return trans;
}

vec3 collectLight(vec3 pos)
{
#ifdef DEBUG
	if (params.options.z == 1) return vec3(1);
#endif
	vec3 S = vec3(0);
	for (int i = 0; i < lights.config.x; ++i) {
		vec3 Ldir = normalize(lights.data[i].pos.xyz-pos);
		vec3 shadow = getTransmittance(pos, Ldir, min(SHADOWRANGE, length(lights.data[i].pos.xyz-pos)), false);
		float Ldist = length(lights.data[i].pos.xyz - pos);
		float Lattenuation = distanceAttenuation(Ldist);
		
		
		S += lights.data[i].color.xyz * Lattenuation * shadow;
	}
	return S;
}

vec3 collectLightSurface(vec3 pos, vec3 normal)
{
	vec3 S = vec3(0);
	for (int i = 0; i < lights.config.x; ++i) {
		vec3 Ldir = normalize(lights.data[i].pos.xyz-pos);
		vec3 shadow = vec3(1);
		float cos_term = clamp(dot(Ldir, normal), 0, 1);
		if (cos_term > 0) {
#ifdef DEBUG
			if (params.options.z == 1) shadow = vec3(1);
			else {
#endif
				shadow = getTransmittance(pos+Ldir, Ldir, min(SHADOWRANGE, length(lights.data[i].pos.xyz-pos)), false);
#ifdef DEBUG
			}
#endif
			//shadow = vec3(1);
		}
		float Ldist = length(lights.data[i].pos.xyz - pos);
		float Lattenuation = distanceAttenuation(Ldist);
		
		
		S += lights.data[i].color.xyz * Lattenuation * shadow * cos_term;
	}
	return S;
}

void integrate(inout RayState rayState, out vec3 transmittance, out vec3 scatteredLuminance, out Material mat)
{
	mat = materials.data[rayState.material];
	//vec3 sampleExtinction = max(vec3(0.0000000001), getExtinction(mat));
	vec3 scattering = getScattering(mat);
	vec3 sampleExtinction = getExtinction(mat);

	vec3 S;
	//scatteredLuminance = vec3(0);
	if (rayState.lastlight >= luminance_stepsize && dot(scattering,scattering) > 0) {
		S = collectLight(rayState.pos);
		//S = collectLightSurface(rayState.pos, rayState.normal) * getScattering(mat);
		//S = vec3(rayState.lastlight/luminance_stepsize,1,0);
		//scatteredLuminance = vec3(0,0,0.01);
		rayState.luminance = S;
		rayState.lastlight = 0;
	} else {
		S = rayState.luminance;
	}
	SphericalHarmonics sh;
	getLighting(sh, rayState.pos-rayState.dir*rayState.distance, rayState.pos, -rayState.node - 1);
	S += sh.constant.xyz;
	//S *= rayState.distance;
	//scatteredLuminance = (S - S * exp(-sampleExtinction * rayState.distance)) / sampleExtinction;
	//scatteredLuminance += sh.constant.xyz;
	//scatteredLuminance = S*rayState.distance;
	scatteredLuminance = S*(1.f - exp(-scattering * rayState.distance));

	transmittance = exp(-sampleExtinction * rayState.distance);

}



void main()
{
	
	Ray r;
	r.o = vec3(params.campos);
	r.d = normalize(worldpos-r.o);

	//fragcolor = vec4(pow(sin(r.d*2*M_PI*10),vec3(2)),1);		//TODO
	//return;

	
	vec3 intersection = worldpos;
	uint surfacematerial = in_material;
	vec3 surfacenormal = vertnormal;
	
	vec3 color = vec3(0.0, 0.0, 0.0);
	
	vec3 scatteredLuminance = vec3(0.0,0.0,0.0);
	vec3 transmittance = vec3(1.0);

	RayState rayState;

	if (GetRayState(r.o, r.d, 0, length(worldpos-r.o), rayState)) {
		//fragcolor = vec4(0,0,1,1);
		//return;
		//color = vec3(0.1,0,0);
		Material mat;
		while (max(transmittance) > earlyterminationlimit && StepState(rayState, stepsize_limit)) {
			//scatteredLuminance += vec3(0,0,0.005f);
			//color += vec3(0.01f,0,0);
			if (rayState.density == 0) continue;
			//color += vec3(0,0.01f,0);
			vec3 tr;
			vec3 sl;
			integrate(rayState, tr, sl, mat);
			if (isSolid(mat)) {
				intersection = rayState.pos;
				surfacematerial = rayState.material;
				//surfacenormal = getSurfaceNormal(intersection, r.d);
				surfacenormal = rayState.normal;
				break;
			} else {
				//scatteredLuminance += vec3(0,0.005f,0);
#ifdef DEBUG
				if (params.options.y == 1) {
					vec3 photons_energy = vec3(1);
					FindPhoton(rayState.pos, photonrange, traced.offsets.y, photons_energy);
					sl += photons_energy;
				}
#endif
				//sl += sh.constant.xyz;
				//if (params.options.z == 1)
				scatteredLuminance += transmittance*sl;
				//scatteredLuminance = scatteredLuminance*transmittance + sl;
				//else 
					//scatteredLuminance += sl;
				transmittance *= tr;
			}
		}
#ifdef DEBUG
			if (params.options.w == 1) {
				fragcolor = vec4(vec3(0.01)*rayState.testdata.xyz,1);
				return;
			}
#endif

		color = transmittance*color + scatteredLuminance;
		//fragcolor = vec4(transmittance,1);
		//return;
	}
	//if (cube(r.o, r.d, innervolume.size.xyz, near, far)) {
		/*far = min(far, length(worldpos-r.o));
		float t = near;
		while(t+stepsize_limit.x <= far)
		{
			vec3 pos = r.o + r.d*t;
			vec3 uvs = pos;
			uint material;
			float density;
			SphericalHarmonics sh;
			int node;
			float distance = sampleVolume(uvs, r.d, density, material, node);
			getLighting(sh, uvs, node);
			float step = min(min(max(distance, stepsize_limit.x),stepsize_limit.y), far-t);
			Material mat = materials.data[material];
			if (density > 0) {
			
				if (isSolid(mat, density)) {
					intersection = pos;
					surfacematerial = material;
					surfacenormal = getSurfaceNormal(intersection, r.d);
					break;
				} else {
					vec3 sampleExtinction = max(vec3(0.0000000001), density * getExtinction(mat));

					for (int i = 0; i < lights.config.x; ++i) {
						float near2, far2;
						vec3 Ldir = normalize(lights.data[i].pos.xyz-pos);
						vec3 shadow = vec3(1);
						if (cube(pos, Ldir, innervolume.size.xyz, near2, far2)) {
							shadow = getTransmittance(pos+Ldir*near2, Ldir, min(min(SHADOWRANGE, length(lights.data[i].pos.xyz-pos)), far2)-near2, STEPSIZE_SHADOW, false);
							//shadow = vec3(0.1);
						}
						float Ldist = length(lights.data[i].pos.xyz - pos);
						float Lattenuation = distanceAttenuation(Ldist);
						
						
						vec3 S = lights.data[i].color.xyz * Lattenuation * shadow * density * getScattering(mat);
						vec3 Sint = (S - S * exp(-sampleExtinction * step)) / sampleExtinction;
						scatteredLuminance += transmittance * Sint;
					}
					//gatherPhotonsVolume(pos, photonrange, photons_energy);			//TODO implement the surface version here
#ifdef DEBUG
					if (params.options.y == 1) {
						vec3 photons_energy = vec3(1);
						FindPhoton(pos, photonrange, traced.offsets.y, photons_energy);
						scatteredLuminance += photons_energy * transmittance;
					}
#endif
					scatteredLuminance += sh.constant.xyz * transmittance;
					// Evaluate transmittance to view independentely
					transmittance *= exp(-sampleExtinction * step);
				}
				
			}
			t += step;
		}

		// Apply volumetric on scene
		color = transmittance*color + scatteredLuminance;
	}*/


	Material m = materials.data[surfacematerial];
	vec3 color2 = collectLightSurface(intersection, surfacenormal);

	color2 *= m.albedo.xyz;		//albedo is applied to surface photons here


#ifdef DEBUG
	if (params.options.y == 1) {
		vec3 photons_energy = vec3(0);
		FindPhoton(intersection, photonrange, 0, photons_energy);
		color2 += photons_energy;
	}
#endif


	color2 *= transmittance;
	
	fragcolor = vec4(pow(color+color2, vec3(1.0/2.2)),1.0); // simple linera to gamma
	//fragcolor = vec4(lights.data[0].pos, 1);

}