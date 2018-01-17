#version 450

layout(std430, set = 0, binding = 0) readonly buffer param_block {
	mat4 view_projection;
	mat4 model;
	vec4 campos;
	float near;
} params;

layout(std430, set = 0,binding = 1) buffer VMBit
{
	uvec4 dim;
	float value[];
} bits;

layout(location = 0) out vec4 fragcolor;

layout(location = 0) in vec3 color;
layout(location = 1) smooth in vec3 worldpos;

void main()
{
	uvec2 pos = uvec2(uint(gl_FragCoord.x), uint(gl_FragCoord.y));
	uint coord = pos.x + pos.y * bits.dim.x + bits.dim.z; //z: offset
	//float depth = gl_FragCoord.z;
	float depth = length(worldpos - params.campos.xyz);  //could be optimized
	//bits.value[coord] = depth;
	if (depth < params.near) {
		bits.value[coord] = 1;
		fragcolor = vec4(color, 1);
	} else {
		bits.value[coord] = 0;
		fragcolor = vec4(0, 0, 0, 1);
	}
}
