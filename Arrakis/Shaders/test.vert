#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec3 inColor;

layout(location = 0) out vec3 fragColor;

out gl_PerVertex { vec4 gl_Position; };

/*layout(std430, set = 0, binding = 0) readonly buffer SceneData {
  mat4 perspective;
}
gScenedata;*/

layout(set = 0, binding = 0) readonly uniform ObjectData { mat4 mTransform; }
gObjectdata;

void main() {
  gl_Position = gObjectdata.mTransform * vec4(inPosition, 1.0);
  fragColor = inColor;
}