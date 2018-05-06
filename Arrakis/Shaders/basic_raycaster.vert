#version 450

layout(std140, set = 0, binding = 0) readonly buffer param_block {
	vec4 light_pos;
	vec4 light_color;
	mat4 model;
	mat4 view_projection;
	vec4 campos;
	ivec4 options;
} params;

layout(location = 0) in vec3 in_pos;
layout(location = 1) in vec3 in_normal;
layout(location = 2) in vec3 in_color;
layout(location = 3) in uint in_material;

//out vec3 color;
layout(location = 0) out vec3 color;
layout(location = 1) smooth out vec3 worldpos;
layout(location = 2) smooth out vec3 out_normal;
layout(location = 3) out flat uint out_material;

void main()
{
	vec3 world_pos = vec3(params.model * vec4(in_pos, 1.0));
	gl_Position = params.view_projection * vec4(world_pos, 1.0);
	
	color = in_color;
	out_material = in_material;
	
	worldpos = world_pos;
	out_normal = dot(params.campos.xyz-worldpos, in_normal) >= 0 ? in_normal : -in_normal;
	
	//gl_Position = vec4(in_pos, 1.0);
	//color = params.light_color * brightness;
}
