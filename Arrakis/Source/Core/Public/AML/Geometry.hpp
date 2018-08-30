#pragma once

#include "AML/mat/invmat.hpp"
#include "AML/mat/mat.hpp"
#include "AML/vec/vec.hpp"

namespace AML
{
template <typename Type>
FUNC_SPEC mat<Type, 4, 4> scale(const vec<Type, 3>& v) {
    mat<Type, 4, 4> ret;

    ret[0][0] = v[0];
    ret[1][1] = v[1];
    ret[2][2] = v[2];

    return ret;
}

template <typename Type>
FUNC_SPEC mat<Type, 4, 4> translate(const vec<Type, 3>& v) {
    mat<Type, 4, 4> ret;

    ret[0][3] = v[0];
    ret[1][3] = v[1];
    ret[2][3] = v[2];

    return ret;
}

template <typename Type>
FUNC_SPEC mat<Type, 4, 4> rotate(const Type& angle, const vec<Type, 3>& axis) {
    Type c = static_cast<Type>(cos(angle));
    Type s = static_cast<Type>(sin(angle));
    vec<Type, 3> u = normalize(axis);
    //This could be better
    return transpose(mat<Type, 4, 4>(
      c + u.x * u.x * (1 - c), u.y * u.x * (1 - c) + u.z * s, u.x * u.z * (1 - c) - u.y * s, 0,
      u.x * u.y * (1 - c) - u.z * s, c + u.y * u.y * (1 - c), u.y * u.z * (1 - c) + u.x * s, 0,
      u.x * u.z * (1 - c) + u.y * s, u.y * u.z * (1 - c) - u.x * s, c + u.z * u.z * (1 - c), 0, 0,
      0, 0, 1));
}

template <typename Type>
FUNC_SPEC invmat<Type, 4> scaleInv(const vec<Type, 3>& v) {
    return invmat<Type, 4>(scale(v), scale(static_cast<Type>(1) / v));
}

template <typename Type>
FUNC_SPEC invmat<Type, 4> translateInv(const vec<Type, 3>& v) {
    return invmat<Type, 4>(translate(v), translate(-v));
}

template <typename Type>
FUNC_SPEC invmat<Type, 4> rotateInv(const Type& angle, const vec<Type, 3>& axis) {
    auto m = rotate(angle, axis);
    return invmat<Type, 4>(m, transpose(m));
}

}  // namespace AML
