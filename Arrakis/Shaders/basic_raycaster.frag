#version 450


#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

//#define NHIST 2
//const int NITER = 3;
#define SPACE_PARTITIONING 2
#define SPACE_PARTITIONING_LEAF 4
#define INFINITY 100000

#define DEBUG

const vec2 stepsize_limit = vec2(0.005, 0.05);
const float STEPSIZE_SHADOW = 0.05;
const float SHADOWRANGE = 3;
const float photonrange = 0.003f;

in vec4 gl_FragCoord;

layout(std140, set = 0, binding = 0) readonly buffer param_block {
	vec4 light_pos;
	vec4 light_color;
	mat4 model;
	mat4 view_projection;
	vec4 campos;
	ivec4 options;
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



int lastleaf = -1;
vec3 lastposa = vec3(0);
vec3 lastposb = vec3(0);
vec3 lastscale = vec3(1);

float lerp(float a, float b, float f ) {return (b-a)*f + a;}

bool cube(vec3 org, vec3 dir, vec3 size, out float near, out float far)	
{
	org /= size;
	dir = normalize(dir/size);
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

SphericalHarmonics interpolate(vec3 uvs, uvec3 cachesize, uint cacheoffset, vec4 leafpos)			//using Trilinear interpolation
{
	uvs = max(vec3(0), min(uvs, vec3(1)));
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
	//ret.constant = c0;

	/*ret.constant.xyz = uvs*leafpos.w + irradiance.entries[cacheoffset + pos.x*cachesize.y*cachesize.z + pos.y*cachesize.z + pos.z].pos.xyz;

	ret.constant.z = lerp(0.2f,0.7f,ret.constant.z);
	ret.constant.xyz /= 40;*/
	return ret;
}

float sampleVolume(vec3 uvs, vec3 dir, out float density, out uint material, out SphericalHarmonics sh) //return possible step distance
{
	uvs /= innervolume.size.xyz;
	
	density = 0;
	material = 0;

	if(uvs.x<0 || uvs.y<0 || uvs.z<0 ||
      uvs.x>=1 || uvs.y>=1 || uvs.z>=1) {
		  float near, far;
		  bool hit = cube(uvs, dir, vec3(1), near, far);
		  return hit ? near : INFINITY;				//return distance to the volume
	  }

	int node;
	if (lastleaf > -1 && uvs.x >= lastposa.x && uvs.x < lastposb.x && uvs.y >= lastposa.y && uvs.y < lastposb.y && uvs.z >= lastposa.z && uvs.z < lastposb.z) {
		node = lastleaf;
		uvs = (uvs-lastposa)/(lastposb-lastposa);
	} else {
		lastleaf = -1;
		lastposa = vec3(0);
		lastposb = vec3(1);
		vec3 subspace = vec3(1) / vec3(SPACE_PARTITIONING);		//vec3 is used, because the SPACE_PARTITIONING could vary on different axises
		lastscale = vec3(1);

		node = innervolume.dim.w;		//starting node
		while (node > 0) {		//existing inner node (not leaf, not nullptr)
			vec3 voxelUvs = max(vec3(0.0),min(uvs*vec3(SPACE_PARTITIONING), vec3(SPACE_PARTITIONING)-0.5));
			uvec3 intCoord = uvec3(voxelUvs.x, voxelUvs.y, voxelUvs.z);
			node = innervolume.blocks[node-1].nodes[intCoord.z * SPACE_PARTITIONING * SPACE_PARTITIONING + intCoord.y * SPACE_PARTITIONING + intCoord.x];
			uvs = (uvs - subspace * vec3(intCoord)) / subspace;
			lastscale *= subspace;
			lastposb *= subspace;
			lastposa += lastposb * intCoord;
		}
		if (node == 0) {
			float near, far;
			bool hit = cube(uvs, dir, vec3(1), near, far);
			far = length(dir*far*lastscale);						//if the subspace is not a cube: far *= length(dir*far*lastscale)
			return hit ? far : 0;				//return distance to the end of the empty space
			//return 0;
		}

		//leaf
		node = -node - 1;
		lastleaf = node;
		lastposb += lastposa;
	}
	vec3 leaf_subspace = vec3(1) / vec3(SPACE_PARTITIONING_LEAF);
	vec3 voxelUvs = max(vec3(0.0),min(uvs*vec3(SPACE_PARTITIONING_LEAF), vec3(SPACE_PARTITIONING_LEAF)-0.5));
	uvec3 intCoord = uvec3(voxelUvs.x, voxelUvs.y, voxelUvs.z);
	density = leafvolume.voxels[node].density[intCoord.z * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF + intCoord.y * SPACE_PARTITIONING_LEAF + intCoord.x];
	material = leafvolume.voxels[node].material[intCoord.z * SPACE_PARTITIONING_LEAF * SPACE_PARTITIONING_LEAF + intCoord.y * SPACE_PARTITIONING_LEAF + intCoord.x];
	density = material == 0 ? 0 : density;
#ifdef DEBUG
	if (params.options.x == 0) {
#endif
	sh = interpolate(uvs, leafvolume.voxels[node].lightingData.xyz, leafvolume.voxels[node].lightingData.w, leafvolume.voxels[node].position);
#ifdef DEBUG
	} else {
		sh.constant = vec4(0);
	}
#endif
	float near, far;
	bool hit = cube((uvs - leaf_subspace * vec3(intCoord)) / leaf_subspace, dir, vec3(1), near, far);
	far = length(dir*far*lastscale*leaf_subspace);
	//return hit ? far : 0;				//return distance to the end of the leaf
	return 0;
}

vec3 getSurfaceNormal(vec3 pos, vec3 dir) {
	vec3 normal = pos;
	normal *= innervolume.dim.xyz;
	normal -= ivec3(normal);
	normal -= 0.5f;
	normal -= dir*0.25f;
	normal /= max(max(abs(normal.x),abs(normal.y)), abs(normal.z));
	normal = ivec3(normal);
	return normal; 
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

bool isSolid(inout Material material, float density)
{
	return density > 0 && material.albedo.w > 0;
}

vec3 getExtinction(inout Material material) {
	return getScattering(material) + getAbsorption(material);
}



vec3 getTransmittance(vec3 pos, vec3 dir, float range, float stepsize, bool solid_last) {
	vec3 trans = vec3(1.0);
	bool solid = false;
	float t=stepsize;
	float laststepsize = stepsize;
	while(t < range && !solid)
	{
			vec3 p = pos + t*dir;

			//float density = getDensity(p);

			uint material;
			float density;
			SphericalHarmonics sh;
			float distance = sampleVolume(p, dir, density, material, sh);
			Material m = materials.data[material];
			solid = isSolid(m, density);

			float step = max(stepsize, distance);

			trans = solid && !solid_last ? vec3(0) : trans * exp(-density * getExtinction(m) * laststepsize);
			solid_last = solid;

			 t += step;
			 laststepsize = step;
	}
	return trans;
}


vec3 lerp(vec3 a, vec3 b, float f) {
	return (b-a)*f + a;
}


bool isPhotonValidVolume(TracedPhoton photon, vec3 pos, float r)
{
	return dot(pos-photon.position.xyz, pos-photon.position.xyz) < r*r;
}

bool isPhotonValidSurface(TracedPhoton photon, vec3 pos, vec3 dir, vec3 normal, float r)
{
	return dot(pos-photon.position.xyz, pos-photon.position.xyz) < r*r &&
		   dot(photon.position.xyz-pos, normal) >= 0 &&
		   dot(normal, -photon.direction.xyz) > 0;
}

bool hitDomain(vec3 dmin, vec3 dmax, vec3 pos, float r)				//sphere-rectangle intersection	(rectangle might be inifnity sized)
{
	vec3 t = vec3(
		clamp(pos.x, dmin.x, dmax.x),
		clamp(pos.y, dmin.y, dmax.y),
		clamp(pos.z, dmin.z, dmax.z)
	);
	return dot(t-pos, t-pos) < r*r;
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



void main()
{
	//vec2 s = gl_FragCoord.xy / vec2(1280.0f, 1024.0f);
	
	mat4 trans = inverse(params.view_projection);
	
	Ray r;
	//r.o = vec3(0,0,0);
	//r.o = vec3(trans * vec4(-2,-2.5,-1,1));
	r.o = vec3(params.campos);
	//r.o = (params.model * vec4(0,0,0,1)).xyz;
	//r.d = normalize(vec3(lerp(-1,1,s.x),lerp(-1,1,s.y),1));
	r.d = normalize(worldpos-r.o);
	
	//fragcolor = vec4(r.o * 0.001, 1);
	
	//fragcolor = vec4((normalize(worldpos-r.o)-r.d) / 2 + vec3(0.5, 0.5, 0.5), 1);
	
	//vec3 o = r.o;
	
	//r.o = lerp(r.o, (trans * vec4(r.o,1)).xyz, 0.01f);
	//r.d = lerp(r.d, normalize(vec3(trans * vec4(o + r.d, 1.0)) - r.o), 0.01f);

	
	vec3 intersection = worldpos;
	uint surfacematerial = in_material;
	vec3 surfacenormal = vertnormal;
	
	vec3 color = vec3(0.0, 0.0, 0.0);
	
	float near;
	float far;
	
    
    //////////////////////////////////////////////////////////////////////////////////////////
    //// Compute intersection with cube containing the bunny
	vec3 scatteredLuminance = vec3(0.0,0.0,0.0);
	vec3 transmittance = vec3(1.0);

	if (cube(r.o, r.d, innervolume.size.xyz, near, far)) {
		far = min(far, length(worldpos-r.o));
		float t = near+stepsize_limit.x;
		float laststepsize = stepsize_limit.x;
		while(t < far)
		{
			vec3 pos = r.o + r.d*t;
			uint material;
			float density;
			SphericalHarmonics sh;
			float distance = sampleVolume(pos, r.d, density, material, sh);
			float step = min(max(distance, stepsize_limit.x),stepsize_limit.y);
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
						vec3 Sint = (S - S * exp(-sampleExtinction * laststepsize)) / sampleExtinction;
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
					transmittance *= exp(-sampleExtinction * laststepsize);
				}
				
			}
			t += step;
			laststepsize = step;
		}

		// Apply volumetric on scene
		color = transmittance*color + scatteredLuminance;
	}


	Material m = materials.data[surfacematerial];
	vec3 color2 = vec3(0,0,0);
	//color2 = m.albedo.xyz;
	for (int i = 0; i < lights.config.x; ++i) {
		vec3 Ldir = lights.data[i].pos.xyz - intersection;
		float Ldist = length(Ldir);
		Ldir /= Ldist;
		float cos_term = clamp(dot(Ldir, surfacenormal), 0, 1);
		vec3 shadow = vec3(1);
		if (cos_term > 0 && cube(intersection, Ldir, innervolume.size.xyz, near, far)) {
			shadow = getTransmittance(intersection+Ldir*near, Ldir, min(min(SHADOWRANGE, Ldist), far)-near, STEPSIZE_SHADOW, true);
			//shadow = vec3(1);
		}
		float Lattenuation = distanceAttenuation(Ldist);
		color2 += lights.data[i].color.xyz * Lattenuation * shadow * cos_term;

	}

	//gatherPhotonsSurface(intersection, r.d, vertnormal, photonrange, photons_energy);			//TODO implement the surface version here
	//KnnVolume(intersection, photonrange, photons_energy);
	//color2 += photons_energy;

	color2 *= m.albedo.xyz;		//albedo is applied to surface photons here


#ifdef DEBUG
	if (params.options.y == 1) {
		vec3 photons_energy = vec3(0);
		FindPhoton(intersection, photonrange, 0, photons_energy);
		color2 += photons_energy;
	}
#endif


	color2 *= transmittance;


	//}

	//color = worldpos;
	//uvec3 asd = uvec3((r.d + vec3(10))*2000);
	//asd = asd%2;
	//color = asd;
	//color /= 1;
	
	fragcolor = vec4(pow(color+color2, vec3(1.0/2.2)),1.0); // simple linera to gamma
	//fragcolor = vec4(lights.data[0].pos, 1);

}