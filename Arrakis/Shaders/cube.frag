#version 450

precision highp float;

in vec3 color;

layout(location = 0) out vec4 fragcolor;

void main()
{
	//fragcolor = vec4(vec3(gl_FragDepth), 0.5);
	fragcolor = vec4(color, 0.5);
}