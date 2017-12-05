#version 450

layout(std140, set = 0, binding = 0) readonly buffer param_block {
	mat4 model;
	mat4 view_projection;
	vec4 campos;
} params;

layout(location = 0) in vec3 in_pos;

void main()
{
	vec3 world_pos = vec3(params.model * vec4(in_pos, 1.0));
	gl_Position = params.view_projection * vec4(world_pos, 1.0);
}
