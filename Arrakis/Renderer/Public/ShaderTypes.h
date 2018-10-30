#pragma once

#include "Core/Public/AML/aml.hpp"

// Typename compatibility with glsl
// type names have to be inside AML namespace, otherwise the name get ambiguous with glm

namespace AML
{
using vec4 = vec<float, 4>;
using vec3 = vec<float, 3>;
using vec2 = vec<float, 2>;
using uvec4 = vec<uint32_t, 4>;
using uvec3 = vec<uint32_t, 3>;
using uvec2 = vec<uint32_t, 2>;
using ivec4 = vec<int32_t, 4>;
using ivec3 = vec<int32_t, 3>;
using ivec2 = vec<int32_t, 2>;
using mat4 = mat<float, 4, 4>;
}  // namespace AML