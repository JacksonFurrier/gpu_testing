#pragma once

#include <vector>
#include <array>

#include "AML/aml.hpp"
#include "glm/glm.hpp"

using namespace AML;

template <typename Type>
using vec3 = vec<Type, 3>;

using vec3f = vec<float, 3>;
using vec3u = vec<uint32_t, 3>;
using vec3i = vec<int32_t, 3>;
using vec3d = vec<double, 3>;

template <typename Type>
std::vector<std::array<Type, 3>> generateVec3() {
    return {
        {static_cast<Type>(0), static_cast<Type>(0), static_cast<Type>(0)}
    };
}