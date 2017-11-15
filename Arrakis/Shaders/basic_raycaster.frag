#version 450

const float SCALE = 3;

const float STEPSIZE = 0.01*SCALE;
const float STEPSIZE_SHADOW = 0.02*SCALE;
const float SHADOWRANGE = 3*SCALE;
const float erosionStrength = 1.0;

const int NUMLIGHTS = 1;
const vec3 LIGHTS_POS[1] = vec3[]( vec3(0.5, 0.5, -0.5) );

const vec3 LIGHTS_COLOR[] = vec3[]( vec3(1, 1, 1) * 4 );

#define FBM_NOISE 1
#define VOLUME_FILTERING_NEAREST 1

in vec4 gl_FragCoord;

layout(std140, set = 0, binding = 0) readonly buffer param_block {
	vec4 light_pos;
	vec4 light_color;
	mat4 model;
	mat4 view_projection;
} params;

//layout(std140, set = 0, binding = 1) uniform sampler3D volume;
layout(std430, set = 0, binding = 1) readonly buffer VolumeBlock {
	uvec3 dim;
	float data[];
} volume;

struct PointLight {
	vec3 pos;
	vec3 color;
};

layout(std430, set = 0, binding = 2) readonly buffer LightBlock {
	uint numlight;
	PointLight data[];
} lights;

layout(location = 0) out vec4 fragcolor;

layout(location = 0) in vec3 vertcolor;
layout(location = 1) in vec3 worldpos;










//const int BUNNY_VOLUME_SIZE = 32;
const vec3 bunnieslation = vec3(0.5, 0.4, -0.5);
//const uint packedBunny[1024] = uint[1024](0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,917504u,917504u,917504u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,1966080u,12531712u,16742400u,16742400u,16723968u,16711680u,8323072u,4128768u,2031616u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,6144u,2063360u,16776704u,33553920u,33553920u,33553920u,33553920u,33520640u,16711680u,8323072u,8323072u,2031616u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,268435456u,402653184u,134217728u,201326592u,67108864u,0u,0u,7168u,2031104u,16776960u,33554176u,33554176u,33554304u,33554176u,33554176u,33554176u,33553920u,16744448u,8323072u,4128768u,1572864u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,805306368u,939524096u,402653184u,478150656u,260046848u,260046848u,260046848u,125832192u,130055680u,67108608u,33554304u,33554304u,33554304u,33554304u,33554304u,33554304u,33554304u,33554176u,16776704u,8355840u,4128768u,917504u,0u,0u,0u,0u,0u,0u,0u,0u,0u,805306368u,1056964608u,1056964608u,528482304u,528482304u,260046848u,260046848u,260046848u,130039296u,130154240u,67108739u,67108807u,33554375u,33554375u,33554370u,33554368u,33554368u,33554304u,33554304u,16776960u,8330240u,4128768u,393216u,0u,0u,0u,0u,0u,0u,0u,0u,939524096u,1040187392u,1040187392u,520093696u,251658240u,251658240u,260046848u,125829120u,125829120u,130088704u,63045504u,33554375u,33554375u,33554375u,33554407u,33554407u,33554370u,33554370u,33554374u,33554310u,16776966u,4144642u,917504u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,15360u,130816u,262017u,4194247u,33554383u,67108847u,33554415u,33554407u,33554407u,33554375u,33554375u,33554318u,2031502u,32262u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,31744u,130816u,262019u,2097151u,134217727u,134217727u,67108863u,33554415u,33554407u,33554415u,33554383u,2097102u,982926u,32262u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,31744u,130816u,524263u,117964799u,127926271u,134217727u,67108863u,16777215u,4194303u,4194303u,2097151u,1048574u,65422u,16134u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3u,31751u,130951u,524287u,252182527u,261095423u,261095423u,59768830u,2097150u,1048574u,1048575u,262143u,131070u,65534u,16134u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,7u,31751u,130959u,503840767u,520617982u,529530879u,261095423u,1048575u,1048574u,1048574u,524286u,524287u,131070u,65534u,16134u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3u,1799u,32527u,134348750u,1040449534u,1057488894u,520617982u,51380223u,1048575u,1048575u,524287u,524287u,524287u,131070u,65534u,15886u,6u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,1536u,3968u,8175u,65535u,1006764030u,1040449534u,1057488894u,50855934u,524286u,524286u,524287u,524287u,524286u,262142u,131070u,65534u,32270u,14u,6u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3968u,8160u,8191u,805371903u,2080505854u,2114191358u,101187582u,34078718u,524286u,524286u,524286u,524286u,524286u,524286u,262142u,131070u,32766u,8078u,3590u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,8128u,8176u,16383u,2013331455u,2080505854u,235143166u,101187582u,524286u,1048574u,1048574u,1048574u,1048574u,524286u,524286u,262142u,131070u,32766u,16382u,8070u,1024u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,8160u,8184u,1879064574u,2013331455u,470024190u,67371006u,524286u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,524286u,524286u,262142u,65534u,16382u,8160u,1024u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,8128u,8184u,805322750u,402718719u,134479870u,524286u,524286u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,524286u,262142u,65534u,16382u,16368u,1792u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3968u,8184u,16382u,131071u,262142u,524286u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,524286u,262142u,65534u,16382u,16368u,1792u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,1792u,8184u,16380u,65535u,262143u,524286u,524286u,1048574u,1048574u,1048575u,1048574u,1048574u,1048574u,1048574u,524286u,262142u,65534u,16376u,16368u,1792u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,8176u,16376u,32767u,262143u,524286u,1048574u,1048574u,1048575u,1048575u,1048575u,1048575u,1048574u,1048574u,524286u,262142u,32766u,16376u,8176u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,4032u,8184u,32766u,262142u,524286u,524286u,1048575u,1048574u,1048574u,1048574u,1048574u,1048574u,1048574u,524286u,262142u,32766u,16376u,8176u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,384u,8184u,32766u,131070u,262142u,524286u,1048575u,1048574u,1048574u,1048574u,1048574u,1048574u,524286u,524286u,131070u,32766u,16368u,1920u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,4080u,32764u,65534u,262142u,524286u,524286u,524286u,1048574u,1048574u,524286u,524286u,524286u,262142u,131070u,32764u,8160u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,256u,16376u,32760u,131068u,262140u,262142u,524286u,524286u,524286u,524286u,524286u,262142u,131070u,65532u,16368u,3840u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3968u,32752u,65528u,131068u,262142u,262142u,262142u,262142u,262142u,262142u,262140u,131064u,32752u,7936u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,8064u,32736u,65528u,131070u,131070u,131070u,131070u,131070u,131070u,65532u,32752u,8160u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,3456u,16376u,32764u,65534u,65534u,65534u,32766u,32764u,16380u,4048u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,48u,2680u,8188u,8188u,8188u,8188u,4092u,120u,16u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,120u,248u,508u,508u,508u,248u,240u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,96u,240u,504u,504u,504u,240u,96u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,224u,224u,224u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u,0u);


float sampleVolume(vec3 uvs) 
{
	uvs /= SCALE;
	
	if(uvs.x<-0.001 || uvs.y<-0.001 || uvs.z<-0.001 ||
      uvs.x>1.001 || uvs.y>1.001 || uvs.z>1.001)
    	return 0.0;
	
	vec3 voxelUvs = max(vec3(0.0),min(uvs*vec3(volume.dim), vec3(volume.dim)-1.0));
	uvec3 intCoord = uvec3(voxelUvs.x, voxelUvs.y, voxelUvs.z);
	return volume.data[intCoord.z * volume.dim.x * volume.dim.y + intCoord.y * volume.dim.x + intCoord.x];
		/*uvs.y *= -1;
		uvs /= SCALE;
		uvs += bunnieslation;
    vec3 voxelUvs = max(vec3(0.0),min(uvs*vec3(BUNNY_VOLUME_SIZE), vec3(BUNNY_VOLUME_SIZE)-1.0));
		voxelUvs = uvec3(BUNNY_VOLUME_SIZE-voxelUvs.z-1, voxelUvs.y, BUNNY_VOLUME_SIZE-voxelUvs.x-1);
    uvec3 intCoord = uvec3(voxelUvs.x, voxelUvs.y, voxelUvs.z);
    uint arrayCoord = intCoord.x + intCoord.z*uint(BUNNY_VOLUME_SIZE);
	
    // Very simple clamp to edge. It would be better to do it for each texture sample
    // before the filtering but that would be more expenssive...
    // Also adding small offset to catch cube intersection floating point error
    if(uvs.x<-0.001 || uvs.y<-0.001 || uvs.z<-0.001 ||
      uvs.x>1.001 || uvs.y>1.001 || uvs.z>1.001)
    	return 0.0;
   
    // 1 to use nearest instead
#if VOLUME_FILTERING_NEAREST
    // sample the uint representing a packed volume data of 32 voxel (1 or 0)
    uint bunnyDepthData = bun.data[arrayCoord];
		//bunnyDepthData = bunnyDepthData | 1 ;
    float voxel = (bunnyDepthData & (1u<<intCoord.y)) > 0u ? 1.0 : 0.0;
#else
    uvec3 intCoord2 = min(intCoord+uvec3(1), uvec3(BUNNY_VOLUME_SIZE-1));
    
    uint arrayCoord00 = intCoord.x  + intCoord.z *uint(BUNNY_VOLUME_SIZE);
    uint arrayCoord01 = intCoord.x  + intCoord2.z*uint(BUNNY_VOLUME_SIZE);
    uint arrayCoord10 = intCoord2.x + intCoord.z *uint(BUNNY_VOLUME_SIZE);
    uint arrayCoord11 = intCoord2.x + intCoord2.z*uint(BUNNY_VOLUME_SIZE);
    
    uint bunnyDepthData00 = bun.data[arrayCoord00];
    uint bunnyDepthData01 = bun.data[arrayCoord01];
    uint bunnyDepthData10 = bun.data[arrayCoord10];
    uint bunnyDepthData11 = bun.data[arrayCoord11];
        
    float voxel000 = (bunnyDepthData00 & (1u<<intCoord.y)) > 0u ? 1.0 : 0.0;
    float voxel001 = (bunnyDepthData01 & (1u<<intCoord.y)) > 0u ? 1.0 : 0.0;
    float voxel010 = (bunnyDepthData10 & (1u<<intCoord.y)) > 0u ? 1.0 : 0.0;
    float voxel011 = (bunnyDepthData11 & (1u<<intCoord.y)) > 0u ? 1.0 : 0.0;
    float voxel100 = (bunnyDepthData00 & (1u<<intCoord2.y)) > 0u ? 1.0 : 0.0;
    float voxel101 = (bunnyDepthData01 & (1u<<intCoord2.y)) > 0u ? 1.0 : 0.0;
    float voxel110 = (bunnyDepthData10 & (1u<<intCoord2.y)) > 0u ? 1.0 : 0.0;
    float voxel111 = (bunnyDepthData11 & (1u<<intCoord2.y)) > 0u ? 1.0 : 0.0;
    
    vec3 d = voxelUvs - vec3(intCoord);
    
    voxel000 = mix(voxel000,voxel100, d.y);
    voxel001 = mix(voxel001,voxel101, d.y);
    voxel010 = mix(voxel010,voxel110, d.y);
    voxel011 = mix(voxel011,voxel111, d.y);
    
    voxel000 = mix(voxel000,voxel010, d.x);
    voxel001 = mix(voxel001,voxel011, d.x);
    
    float voxel = mix(voxel000,voxel001, d.z);
#endif
    
    return voxel;*/
}










float lerp(in float a, in float b, in float f) {return (b-a)*f + a;}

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

vec3 getScattering(vec3 pos) {
	return 25.0*vec3(0.25,0.5,1.0);			//standard bunny values
}

vec3 getAbsorption(vec3 pos) {
	return 0.0 * vec3(0.75,0.5,0.0);			//standard bunny values
}

vec3 getExtinction(vec3 pos) {
	return getScattering(pos) + getAbsorption(pos);
}

float getDensity(vec3 cubePos)
{
	float density = sampleVolume(cubePos);

	//float density = sin(cubePos.x / SCALE) * sin(cubePos.y / SCALE) * sin(cubePos.z / SCALE) > 0.8 ? 1 : 0;
	
	//vec3 d = cubePos - vec3(1, 1, 2);
	//float density = length(d) < 2 ? 1 : 0;
	
	//float density = 0;
	
	return density;
}



vec3 getTransmittance(vec3 pos, vec3 dir, float range, float stepsize) {
	vec3 trans = vec3(1.0);
	for(float t=0.0; t < range; t+=stepsize)
	{
			vec3 p = pos + t*dir;
			float density = getDensity(p);
			trans *= exp(-density * getExtinction(p) * stepsize);
	}
	return trans;
}


bool cube(vec3 org, vec3 dir, out float near, out float far)
{
	org /= SCALE;
	dir /= SCALE;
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
	return near < far && far > 0.0;
}

vec3 lerp(vec3 a, vec3 b, float f) {
	return (b-a)*f + a;
}

void main()
{
	vec2 s = gl_FragCoord.xy / vec2(1280.0f, 1024.0f);
	
	mat4 trans = inverse(params.view_projection);
	
	Ray r;
	//r.o = vec3(0,0,0);
	r.o = vec3(trans * vec4(0,0,0,1));
	//r.o = (params.model * vec4(0,0,0,1)).xyz;
	//r.d = normalize(vec3(lerp(-1,1,s.x),lerp(-1,1,s.y),1));
	r.d = normalize(worldpos-r.o);
	
	//fragcolor = vec4(r.o * 0.001, 1);
	
	//fragcolor = vec4((normalize(worldpos-r.o)-r.d) / 2 + vec3(0.5, 0.5, 0.5), 1);
	
	//vec3 o = r.o;
	
	//r.o = lerp(r.o, (trans * vec4(r.o,1)).xyz, 0.01f);
	//r.d = lerp(r.d, normalize(vec3(trans * vec4(o + r.d, 1.0)) - r.o), 0.01f);

	
	vec3 intersection = worldpos;
	
	vec3 color = vec3(0.0, 0.0, 0.0);
	
	
	for (int i = 0; i < NUMLIGHTS; ++i) {
		vec3 shadow = getTransmittance(intersection, normalize(LIGHTS_POS[i]-intersection), SHADOWRANGE, STEPSIZE_SHADOW);
		float Ldist = length(LIGHTS_POS[i] - intersection);
		float Lattenuation = distanceAttenuation(Ldist);

		color += LIGHTS_COLOR[i] * Lattenuation * shadow;

	}
	
	color *= vertcolor;
    
    //////////////////////////////////////////////////////////////////////////////////////////
    //// Compute intersection with cube containing the bunny
	vec3 scatteredLuminance = vec3(0.0,0.0,0.0);
	vec3 transmittance = vec3(1.0);

	float near;
	float far;
	if (cube(r.o, r.d, near, far)) {
		far = min(far, length(worldpos-r.o));
		for(float t = near; t < far; t += STEPSIZE)
		{
			vec3 pos = r.o + r.d*t;
			float density = getDensity(pos);
			if (density > 0) {
			
				vec3 sampleExtinction = max(vec3(0.0000000001), density * getExtinction(pos));

				for (int i = 0; i < NUMLIGHTS; ++i) {
					vec3 shadow = getTransmittance(pos, normalize(LIGHTS_POS[i]-pos), SHADOWRANGE, STEPSIZE_SHADOW);
					float Ldist = length(LIGHTS_POS[i] - pos);
					float Lattenuation = distanceAttenuation(Ldist);
					
					
					vec3 S = LIGHTS_COLOR[i] * Lattenuation * shadow * density * getScattering(pos);
					vec3 Sint = (S - S * exp(-sampleExtinction * STEPSIZE)) / sampleExtinction;
					scatteredLuminance += transmittance * Sint;

					
				}
				// Evaluate transmittance to view independentely
				transmittance *= exp(-sampleExtinction * STEPSIZE);
			}

		}

		// Apply volumetric on scene
		color = transmittance*color + scatteredLuminance;
	}
	//}

	
	fragcolor = vec4(pow(color, vec3(1.0/2.2)),1.0); // simple linera to gamma
	//if (lights.numlight == 1) fragcolor = vec4(1);

}