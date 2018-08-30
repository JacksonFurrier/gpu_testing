#pragma once

#include "Core/Public/AML/mat/invmat.hpp"
#include "Core/Public/AML/mat/mat.hpp"
#include "Core/Public/AML/vec/vec.hpp"

#include "Core/Public/AML/setup.hpp"

namespace AML
{
template <typename Type>
FUNC_DECL mat<Type, 4, 4> Scale(const vec<Type, 3>& v) {
    mat<Type, 4, 4> ret;

    ret[0][0] = v[0];
    ret[1][1] = v[1];
    ret[2][2] = v[2];

    return ret;
}

template <typename Type>
FUNC_DECL mat<Type, 4, 4> Translate(const vec<Type, 3>& v) {
    mat<Type, 4, 4> ret;

    ret[0][3] = v[0];
    ret[1][3] = v[1];
    ret[2][3] = v[2];

    return ret;
}

template <typename Type>
FUNC_DECL mat<Type, 4, 4> Rotate(const Type& angle, const vec<Type, 3>& axis) {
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
FUNC_DECL invmat<Type, 4> ScaleInv(const vec<Type, 3>& v) {
    return invmat<Type, 4>(scale(v), scale(static_cast<Type>(1) / v));
}

template <typename Type>
FUNC_DECL invmat<Type, 4> TranslateInv(const vec<Type, 3>& v) {
    return invmat<Type, 4>(translate(v), translate(-v));
}

template <typename Type>
FUNC_DECL invmat<Type, 4> RotateInv(const Type& angle, const vec<Type, 3>& axis) {
    auto m = rotate(angle, axis);
    return invmat<Type, 4>(m, transpose(m));
}

// aForward is only used of the camera is aligned with the specified aUp vector
// In that case, aForward is used instead
template <typename Type>
FUNC_DECL mat<Type, 4, 4> LookAt(const vec<Type, 3>& aEyepos, const vec<Type, 3>& aLookAt,
                                 const vec<Type, 3>& aUp, const vec<Type, 3>& aForward) {
    mat<Type, 4, 4> ret;
    auto vDir = normalize(aLookAt - aEyepos);
    auto vSide = cross(aUp, vDir);
    if (sqLength(vSide) < std::numeric_limits<Type>::min()) {
        vSide = cross(-aForward, vDir);
    }
    vSide = normalize(vSide);
    auto vUp = cross(vDir, vSide);
    SetColoumn(ret, vSide, 0);
    SetColoumn(ret, vUp, 1);
    SetColoumn(ret, vDir, 2);
    SetColoumn(ret, -aEyepos, 3);

    return ret;
}

// aAspectRatio = width / height
template <typename Type>
FUNC_DECL mat<Type, 4, 4> Perspective(Type aAspectRatio, Type aFOVy, Type aNear, Type aFar) {
    mat<Type, 4, 4> ret;

    Type d = static_cast<Type>(tan(aFOVy / 2));
    ret[0][0] = 1 / (aAspectRatio * d);
    ret[1][1] = 1 / d;
    ret[3][2] = 1;
    ret[2][2] = aFar / (aNear - aFar);
    ret[2][3] = -(aFar * aNear) / (aFar - aNear);
    ret[3][3] = 0;

    return ret;
}

}  // namespace AML
