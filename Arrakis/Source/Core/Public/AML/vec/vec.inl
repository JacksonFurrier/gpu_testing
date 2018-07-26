#pragma once

#include "AML/setup.hpp"
#include "AML/simd.h"

namespace AML {
    //template <typename Type, uint32_t dim>
    //FUNC_DECL Type length(const vec<Type, dim> &vec) {}

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER vec<Type, dim> operator+(const vec<Type, dim> &v1, const vec<Type, dim> &v2)
    {
        vec<Type, dim> ret = v1;
        ret += v2;
        return ret;
    }
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_QUALIFIER vec<Type, dim> operator+(const vec<Type, dim> &v1, const Scalar &value)
    {
        vec<Type, dim> ret = v1;
        ret += value;
        return ret;
    }
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_QUALIFIER vec<Type, dim> operator+(const Scalar &value, const vec<Type, dim> &v1)
    {
        vec<Type, dim> ret = v1;
        ret += value;
        return ret;
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER vec<Type, dim> operator-(const vec<Type, dim> &v1, const vec<Type, dim> &v2)
    {
        vec<Type, dim> ret = v1;
        ret -= v2;
        return ret;
    }
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_QUALIFIER vec<Type, dim> operator-(const vec<Type, dim> &v1, const Scalar &value)
    {
        vec<Type, dim> ret = v1;
        ret -= value;
        return ret;
    }
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_QUALIFIER vec<Type, dim> operator-(const Scalar &value, const vec<Type, dim> &v1)
    {
        vec<Type, dim> ret = v1;
        ret -= value;
        return -ret;
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER vec<Type, dim> operator*(const vec<Type, dim> &v1, const vec<Type, dim> &v2)
    {
        vec<Type, dim> ret = v1;
        ret *= v2;
        return ret;
    }
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_QUALIFIER vec<Type, dim> operator*(const vec<Type, dim> &v1, const Scalar &value)
    {
        vec<Type, dim> ret = v1;
        ret *= value;
        return ret;
    }
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_QUALIFIER vec<Type, dim> operator*(const Scalar &value, const vec<Type, dim> &v1)
    {
        vec<Type, dim> ret = v1;
        ret *= value;
        return ret;
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER vec<Type, dim> operator/(const vec<Type, dim> &v1, const vec<Type, dim> &v2)
    {
        vec<Type, dim> ret = v1;
        ret /= v2;
        return ret;
    }
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_QUALIFIER vec<Type, dim> operator/(const vec<Type, dim> &v1, const Scalar &value)
    {
        vec<Type, dim> ret = v1;
        ret /= value;
        return ret;
    }
    template <typename Type, uint32_t dim, typename Scalar>
    FUNC_QUALIFIER vec<Type, dim> operator/(const Scalar &value, const vec<Type, dim> &v1)
    {
        vec<Type, dim> ret = value;
        ret /= v1;
        return ret;
    }

    template <typename Type>
    FUNC_QUALIFIER vec<Type, 3> cross(const vec<Type, 3> &v1, const vec<Type, 3> &v2) 
    {
        return vec<Type, 3>(
            v1.y * v2.z - v2.y * v1.z,
            v1.z * v2.x - v2.z * v1.x,
            v1.x * v2.y - v2.x * v1.y
        );
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER Type distance(const vec<Type, dim> &v1, const vec<Type, dim> &v2)
    {
        vec<Type, dim> v(v1-v2);
        return v.length();
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER Type dot(const vec<Type, dim> &v1, const vec<Type, dim> &v2)
    {
        vec<Type, dim> v(v1 * v2);
        return v.sumElements();
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER vec<Type, dim> faceforward(const vec<Type, dim> &N, const vec<Type, dim> &I, const vec<Type, dim> &Nref)
    {
        return (dot(Nref, I) < 0 ? N : -N);
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER Type length(const vec<Type, dim> &v)
    {
        return v.length();
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER Type sqLength(const vec<Type, dim> &v)
    {
        return v.sqLength();
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER vec<Type, dim> normalize(const vec<Type, dim> &v)
    {
        return v / v.length();
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER vec<Type, dim> reflect(const vec<Type, dim> &I, const vec<Type, dim> &N)
    {
        return I - dot(N,I)*static_cast<Type>(2)*N;
    }

    template <typename Type, uint32_t dim>
    FUNC_QUALIFIER vec<Type, dim> refract(const vec<Type, dim> &I, const vec<Type, dim> &N, const Type &eta)
    {
        Type k = 1 - eta * eta * (1 - dot(N, I) * dot(N, I));
        if (k < 0)
            return vec<Type, dim>(0);
        else
            return eta * I - (eta * dot(N, I) + sqrt(k)) * N;
    }
}