#pragma once

#include <vector>

#include "Core/Public/AML/aml.hpp"

namespace AML
{
using vec4 = vec<float, 4>;
using vec3 = vec<float, 3>;
using vec2 = vec<float, 2>;
using uvec4 = vec<uint32_t, 4>;
using uvec3 = vec<uint32_t, 3>;
using uvec2 = vec<uint32_t, 2>;
using mat4 = mat<float, 4, 4>;
using invmat4 = invmat<float, 4>;
using glmat4 = glmat<float, 4, 4>;
}  // namespace AML

struct ArrakisVertex
{
    AML::vec3 pos;
    AML::vec3 normal;
    AML::vec3 color;
};

struct ArrakisModelData
{
    AML::glmat4 mat;
};

class ArrakisMesh
{
  public:
    std::vector<ArrakisVertex> mVertices;
    AML::invmat4 mTransform;

  private:
};