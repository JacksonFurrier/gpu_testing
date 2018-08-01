#pragma once

#include "AML/setup.hpp"
#include "AML/simd.h"

namespace AML {

    //Member functions

    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER CONSTEXPR_CTOR vec<Type, Dim>::vec() {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] = 0;
        }
    }


    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER CONSTEXPR_CTOR vec<Type, Dim>::vec(const Type &value) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] = value;
        }
    }
    /*template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER CONSTEXPR_CTOR vec<Type, Dim>::vec(const Type &value)
    {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] = value;
        }
    }*/

    /*template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER CONSTEXPR_CTOR vec<Type, Dim>::vec(const Type values[Dim])
    {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] = values[i];
        }
    }*/

    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator+=(const vec<Type, Dim> &other) {
        add<Dim, type>(mValues, mValues, other.mValues);
        return *this;
    }

    template <typename Type, uint32_t Dim>
    template <typename Scalar>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator+=(const Scalar &value) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] += value;
        }
        return *this;
    }

    template <typename Type, uint32_t Dim>
    template <typename OtherType>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator+=(const vec<OtherType, Dim> &other) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] += static_cast<Type>(other[i]);
        }
        return *this;
    }


    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator-=(const vec<Type, Dim> &other) {
        subtract<Dim, type>(mValues, mValues, other.mValues);
        return *this;
    }

    template <typename Type, uint32_t Dim>
    template <typename Scalar>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator-=(const Scalar &value) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] -= value;
        }
        return *this;
    }

    template <typename Type, uint32_t Dim>
    template <typename OtherType>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator-=(const vec<OtherType, Dim> &other) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] -= static_cast<Type>(other[i]);
        }
        return *this;
    }



    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator*=(const vec<Type, Dim> &other) {
        multiply<Dim, type>(mValues, mValues, other.mValues);
        return *this;
    }

    template <typename Type, uint32_t Dim>
    template <typename Scalar>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator*=(const Scalar &value) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] *= value;
        }
        return *this;
    }

    template <typename Type, uint32_t Dim>
    template <typename OtherType>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator*=(const vec<OtherType, Dim> &other) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] *= static_cast<Type>(other[i]);
        }
        return *this;
    }



    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator/=(const vec<Type, Dim> &other) {
        divide<Dim, type>(mValues, mValues, other.mValues);
        return *this;
    }

    template <typename Type, uint32_t Dim>
    template <typename Scalar>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator/=(const Scalar &value) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] /= value;
        }
        return *this;
    }

    template <typename Type, uint32_t Dim>
    template <typename OtherType>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator/=(const vec<OtherType, Dim> &other) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] /= static_cast<Type>(other[i]);
        }
        return *this;
    }

    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator=(const vec<Type, Dim> &other) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] = other[i]; //value_type may use a copy constructor -> should not use memcpy
        }
        return *this;
    }

    template <typename Type, uint32_t Dim>
    template <typename Scalar>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator=(const Scalar &value) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] = value;
        }
        return *this;
    }

    template <typename Type, uint32_t Dim>
    template <typename OtherType>
    FUNC_QUALIFIER vec<Type, Dim>& vec<Type, Dim>::operator=(const vec<OtherType, Dim> &other) {
        for (uint32_t i = 0; i < Dim; ++i) {
            mValues[i] = static_cast<Type>(other[i]);
        }
        return *this;
    }


    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER bool vec<Type, Dim>::operator==(const vec<Type, Dim> &other) const {
        for (uint32_t i = 0; i < Dim; ++i) if (mValues[i] != other[i]) return false;
        return true;
    }

    template <typename Type, uint32_t Dim>
    template <typename Scalar>
    FUNC_QUALIFIER bool vec<Type, Dim>::operator==(const Scalar &value) const {
        for (uint32_t i = 0; i < Dim; ++i) if (mValues[i] != value) return false;
        return true;
    }

    template <typename Type, uint32_t Dim>
    template <typename OtherType>
    FUNC_QUALIFIER bool vec<Type, Dim>::operator==(const vec<OtherType, Dim> &other) const {
        for (uint32_t i = 0; i < Dim; ++i) if (mValues[i] != static_cast<Type>(other[i])) return false;
        return true;
    }

    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER Type& vec<Type, Dim>::operator[](uint32_t i) {
        #if USE_ASSERT
            assert(i >= 0 && i < Dim);
        #endif
        return mValues[i];
    }

    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER const Type& vec<Type, Dim>::operator[](uint32_t i) const {
        #if USE_ASSERT
            assert(i >= 0 && i < Dim);
        #endif
        return mValues[i];
    }

    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER Type vec<Type, Dim>::sumElements() const {
        return sum<Dim, type>(mValues);
    }

    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER Type vec<Type, Dim>::sqLength() const {
        vec<Type, Dim> v(*this * *this);
        return v.sumElements();
    }

    template <typename Type, uint32_t Dim>
    FUNC_QUALIFIER Type vec<Type, Dim>::length() const {
        return static_cast<Type>(sqrt(sqLength()));
    }



    //Function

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