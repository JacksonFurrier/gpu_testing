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
	uint value[];
} bits;

layout(location = 0) out vec3 color;
layout(location = 1) smooth out vec3 worldpos;

layout(location = 0) in vec3 in_pos;
layout(location = 1) in vec3 in_normal;
layout(location = 2) in vec3 in_color;
layout(location = 3) in uint in_material;

void main()
{
	vec3 world_pos = vec3(params.model * vec4(in_pos, 1.0));
	gl_Position = params.view_projection * vec4(world_pos, 1.0);
	
	worldpos = world_pos;
	color = in_color;
}
