#version 450

layout(std140, set = 0, binding = 0) readonly buffer param_block {
	mat4 model;
	mat4 view_projection;
	vec4 campos;
} params;

layout(std140, set = 0,binding = 1) buffer VMBit
{
	uvec4 dim;
	uint value[];
} bits;

void main()
{
	//uvec2 pos = uvec2(uint(gl_FragCoord.x), uint(gl_FragCoord.y));
	//uint coord = pos.x + pos.y * bits.dim.x;
	//bits.value[coord] = 12; //uint(gl_FragCoord.z*100);
	bits.value[0] = 4532;
}
