#pragma once

#include "Core/Public/AML/aml.hpp"

using namespace AML;

using vec4 = vec<float, 4>;
using uvec4 = vec<uint32_t, 4>;

using uvec3 = vec<uint32_t, 3>;

struct VertexBlock
{
    uvec4 size;
    struct TracerVertices
    {
        vec4 p0;
        vec4 p1;
        vec4 p2;
        vec4 c0;
        vec4 c1;
        vec4 c2;
    } data;
};
struct VolumeBlock
{
    uvec3 dim;
    vec4 size;
    float data;
};
struct TracedBlock
{
    struct TracedPhoton
    {
        uvec4 data;
        vec4 energy;
        vec4 position;
        vec4 direction;
    } data;
};
struct PhotonBlock
{
    struct Photon
    {
        vec4 energy;
        vec4 direction;
        vec4 position;
    } data;
};
struct RandomBlock
{
    struct RandomState
    {
        float value;
    } values;
};
