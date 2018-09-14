#version 450

layout(std430, set = 0, binding = 0) buffer readonly param_block {
    mat4 view_projection;
    mat4 model;
    vec4 campos;
    vec4 near;
}
params;

layout(std430, set = 0, binding = 1) buffer VMBit {
    uvec4 dim;
    float value[];
}
bits;

layout(location = 0) out vec4 fragcolor;

layout(location = 0) in vec3 color;
layout(location = 1) smooth in vec3 worldpos;

vec4 PixelToAngles(vec2 p, uvec2 size)  //top left corner; size
{
    size /= 2;
    p -= size;                                //p -> [-size/2;size/2)
    vec2 s = vec2(p) / size;                  //p -> [-1;1)
    vec2 s2 = vec2(p.x + 1, p.y + 1) / size;  //bottom right corner
    return vec4(atan(s), atan(s2));
}

void main() {
    uvec2 pos = uvec2(uint(gl_FragCoord.x), uint(gl_FragCoord.y));
    uint coord = pos.x + pos.y * bits.dim.x + bits.dim.z;  //z: offset
    //float depth = gl_FragCoord.z;
    float depth = length(worldpos - params.campos.xyz);  //could be optimized
    //bits.value[coord] = depth;
    if (depth < params.near.x) {
        vec4 ang = PixelToAngles(pos, bits.dim.xy);
        vec2 s = ang.zw - ang.xy;  //size of the area
        bits.value[coord] = s.x * s.y;
        fragcolor = vec4(color, 1);
    }
    else {
        /*vec4 ang = PixelToAngles(pos, bits.dim.xy);
		vec2 s = ang.zw - ang.xy; //size of the area
		bits.value[coord] = s.x*s.y;*/
        bits.value[coord] = 0;
        fragcolor = vec4(0, 0, 0, 1);
    }
    //bits.value[coord] = pos.x < bits.dim.x/2 ? 1 : 0;
}
