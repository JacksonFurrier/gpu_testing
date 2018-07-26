#pragma once

#include <cstdint>
#include "AML/setup.hpp"

namespace AML {

    template <typename Type, uint32_t dim>
    class vec;

    template <typename Type, uint32_t dim>
    FUNC_DECL vec<Type, dim> operator+(const vec<Type, dim> &v1, const vec<Type, dim> &v2);
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_DECL vec<Type, dim> operator+(const vec<Type, dim> &v1, const Scalar &value);
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_DECL vec<Type, dim> operator+(const Scalar &value, const vec<Type, dim> &v1);

    template <typename Type, uint32_t dim>
    FUNC_DECL vec<Type, dim> operator-(const vec<Type, dim> &v1, const vec<Type, dim> &v2);
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_DECL vec<Type, dim> operator-(const vec<Type, dim> &v1, const Scalar &value);
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_DECL vec<Type, dim> operator-(const Scalar &value, const vec<Type, dim> &v1);

    template <typename Type, uint32_t dim>
    FUNC_DECL vec<Type, dim> operator*(const vec<Type, dim> &v1, const vec<Type, dim> &v2);
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_DECL vec<Type, dim> operator*(const vec<Type, dim> &v1, const Scalar &value);
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_DECL vec<Type, dim> operator*(const Scalar &value, const vec<Type, dim> &v1);

    template <typename Type, uint32_t dim>
    FUNC_DECL vec<Type, dim> operator/(const vec<Type, dim> &v1, const vec<Type, dim> &v2);
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_DECL vec<Type, dim> operator/(const vec<Type, dim> &v1, const Scalar &value);
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_DECL vec<Type, dim> operator/(const Scalar &value, const vec<Type, dim> &v1);

    template <typename Type>
    FUNC_DECL vec<Type, 3> cross(const vec<Type, 3> &v1, const vec<Type, 3> &v2);

    template <typename Type, uint32_t dim>
    FUNC_DECL Type distance(const vec<Type, dim> &v1, const vec<Type, dim> &v2);

    template <typename Type, uint32_t dim>
    FUNC_DECL Type dot(const vec<Type, dim> &v1, const vec<Type, dim> &v2);

    template <typename Type, uint32_t dim>
    FUNC_DECL vec<Type, dim> faceforward(const vec<Type, dim> &N, const vec<Type, dim> &I, const vec<Type, dim> &Nref);

    template <typename Type, uint32_t dim>
    FUNC_DECL Type length(const vec<Type, dim> &vec);

    template <typename Type, uint32_t dim>
    FUNC_DECL Type sqLength(const vec<Type, dim> &vec);

    template <typename Type, uint32_t dim>
    FUNC_DECL vec<Type, dim> normalize(const vec<Type, dim> &vec);

    template <typename Type, uint32_t dim>
    FUNC_DECL vec<Type, dim> reflect(const vec<Type, dim> &I, const vec<Type, dim> &N);

    template <typename Type, uint32_t dim>
    FUNC_DECL vec<Type, dim> refract(const vec<Type, dim> &I, const vec<Type, dim> &N, const Type &eta);
}

#include "AML/vec/vec3.hpp"
#include "AML/vec/vec4.hpp"
#include "AML/vec/vec.inl"

