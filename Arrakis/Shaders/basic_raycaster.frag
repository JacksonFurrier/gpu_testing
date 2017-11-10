#version 450

precision highp float;

const float STEPSIZE = 1;
const vec2 VIEW = vec2(0.1, 10);
const vec3 BGCOLOR = vec3(0.05f, 0.02f, 1.0f);

in vec4 gl_FragCoord;

layout(location = 0) out vec4 fragcolor;

float lerp(in float a, in float b, in float f) {return (b-a)*f + a;}

struct Ray {
	vec3 o;
	vec3 d;
};

vec4 sampleVolume(vec3 p) {
	return vec4(sin(p.z), 1, 1, (cos(p.x*10)*cos(p.y*10)*cos(p.z) + 1.0f)/2.0f);
}

void main()
{
	vec2 s = gl_FragCoord.xy / vec2(1280.0f, 1024.0f);
	
	Ray r;
	r.o = vec3(0,0,0);
	r.d = normalize(vec3(lerp(-1,1,s.x),lerp(-1,1,s.y),1));
	
	fragcolor = vec4(0,0,0,1);
	
	float attn = 1.0f;
	
	for (float t = VIEW.x; t < VIEW.y; t += STEPSIZE) {
		vec3 pos = r.o + r.d*t;
		vec4 v = sampleVolume(pos);
	}
	fragcolor.rgb += BGCOLOR*attn;
	
	//fragcolor = vec4(lerp(0,1,s.x), 0, lerp(0,1,s.y), 1.0);
}