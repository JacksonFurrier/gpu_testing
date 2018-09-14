#version 450
#extension GL_ARB_separate_shader_objects : enable

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec3 inColor;

layout(location = 0) out vec3 fragColor;
layout(location = 1) smooth out vec3 worldpos;
layout(location = 2) smooth out vec3 vertnormal;

out gl_PerVertex {
    vec4 gl_Position;
};

layout(set = 0, binding = 0) readonly uniform SceneData {
    mat4 mView;
}
gScenedata;

layout(set = 0, binding = 1) readonly uniform ObjectData {
    mat4 mTransform;
}
gObjectdata;
void main() {
    vec4 pos = gObjectdata.mTransform * vec4(inPosition, 1.0);
    vec4 normal = gObjectdata.mTransform * vec4(inNormal, 0.0);
    gl_Position = gScenedata.mView * pos;
    worldpos = pos.xyz / pos.w;
    vertnormal = normalize(normal.xyz);  // TODO does not work with streched surfaces
    fragColor = inColor;
}