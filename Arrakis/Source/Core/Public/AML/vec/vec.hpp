#pragma once

#include <cstdint>
#include "AML/setup.hpp"

namespace AML {

    template <typename Type, uint32_t Dim>
    class alignas(16) vec {
        static_assert(Dim > 0);
        static const uint32_t dim = Dim;
        using type = vec<Type, dim>;
        using value_type = Type;
        value_type mValues[dim];
    public:

        //Constructors
        FUNC_DECL CONSTEXPR_CTOR vec();
        FUNC_DECL CONSTEXPR_CTOR vec(const Type &value);
        template <typename... Args, 
                    typename = typename std::enable_if<sizeof...(Args) == Dim-1>::type> 
        FUNC_DECL CONSTEXPR_CTOR vec(const Type &first, Args&&... args) {     //To match the behaviour of specialized types
            static_assert(sizeof...(Args) == Dim-1);
            uint32_t ind = 0;
            ((*this)[ind++] = first);
            (((*this)[ind++] = std::forward<Args>(args)),...);      //the [] operator will assert
        }


        template <class OtherType>
        FUNC_DECL CONSTEXPR_CTOR vec(const vec<OtherType, dim> &other)
        {
            for (uint32_t i = 0; i < dim; ++i) {
                mValues[i] = other[i];
            }
        }

        //Functions
        //FUNC_DECL value_type length() const;

        //Operators
        FUNC_DECL vec<Type, Dim>& operator+=(const vec<Type, Dim> &other);
        template <typename Scalar> FUNC_DECL vec<Type, Dim>& operator+=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, Dim>& operator+=(const vec<OtherType, Dim> &other);

        FUNC_DECL vec<Type, Dim>& operator-=(const vec<Type, Dim> &other);
        template <typename Scalar> FUNC_DECL vec<Type, Dim>& operator-=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, Dim>& operator-=(const vec<OtherType, Dim> &other);

        FUNC_DECL vec<Type, Dim>& operator*=(const vec<Type, Dim> &other);
        template <typename Scalar> FUNC_DECL vec<Type, Dim>& operator*=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, Dim>& operator*=(const vec<OtherType, Dim> &other);

        FUNC_DECL vec<Type, Dim>& operator/=(const vec<Type, Dim> &other);
        template <typename Scalar> FUNC_DECL vec<Type, Dim>& operator/=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, Dim>& operator/=(const vec<OtherType, Dim> &other);

        FUNC_DECL vec<Type, Dim>& operator=(const vec<Type, Dim> &other);
        template <typename Scalar> FUNC_DECL vec<Type, Dim>& operator=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, Dim>& operator=(const vec<OtherType, Dim> &other);

        FUNC_DECL bool operator==(const vec<Type, Dim> &other) const;
        template <typename Scalar> FUNC_DECL bool operator==(const Scalar &value) const;
        template <typename OtherType> FUNC_DECL bool operator==(const vec<OtherType, Dim> &other) const;

        FUNC_DECL bool operator!=(const vec<Type, Dim> &other) const {return !(*this == other);}
        template <typename Scalar> FUNC_DECL bool operator!=(const Scalar &value) const {return !(*this == value);}
        template <typename OtherType> FUNC_DECL bool operator!=(const vec<OtherType, Dim> &other) const {return !(*this == other);}

        template <typename OtherType> FUNC_DECL operator vec<OtherType, Dim>() const {
            vec<OtherType, Dim> ret;
            for (uint32_t i = 0; i < dim; ++i) {
                ret[i] = static_cast<OtherType>(mValues[i]);
            }
            return ret;
        }

        FUNC_DECL Type& operator[](uint32_t i);
        FUNC_DECL const Type& operator[](uint32_t i) const;

        FUNC_DECL vec<Type, Dim> operator-() const {
            type ret;
            for (uint32_t i = 0; i < dim; ++i) {
                ret[i] = -mValues[i];
            }
            return ret;
        }

        FUNC_DECL Type sumElements() const;
        FUNC_DECL Type length() const;
        FUNC_DECL Type sqLength() const;
    };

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

