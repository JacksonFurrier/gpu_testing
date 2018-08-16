#pragma once

#include "AML/setup.hpp"

namespace AML {

    template <typename, uint32_t>
    class vec;

    template <typename Type>
    class alignas(16) vec<Type, 4> {    //vec4
        static const uint32_t dim = 4;
        using type = vec<Type, 4>;
        using value_type = Type;
    public:
        Type x,y,z,w;

        //Constructors
        FUNC_DECL CONSTEXPR_CTOR vec();
        FUNC_DECL CONSTEXPR_CTOR vec(const Type &value);
        FUNC_DECL CONSTEXPR_CTOR vec(const Type &x, const Type &y, const Type &z, const Type &w);
        template <class OtherType>
        FUNC_DECL CONSTEXPR_CTOR vec(const vec<OtherType, dim> &other) :
            x(static_cast<Type>(other.x)),
            y(static_cast<Type>(other.y)),
            z(static_cast<Type>(other.z)),
            w(static_cast<Type>(other.w))
            {}

        //Functions
        //FUNC_DECL value_type length() const;

        //Operators
        FUNC_DECL vec<Type, 4>& operator+=(const vec<Type, 4> &other);
        template <typename Scalar> FUNC_DECL vec<Type, 4>& operator+=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, 4>& operator+=(const vec<OtherType, 4> &other);

        FUNC_DECL vec<Type, 4>& operator-=(const vec<Type, 4> &other);
        template <typename Scalar> FUNC_DECL vec<Type, 4>& operator-=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, 4>& operator-=(const vec<OtherType, 4> &other);

        FUNC_DECL vec<Type, 4>& operator*=(const vec<Type, 4> &other);
        template <typename Scalar> FUNC_DECL vec<Type, 4>& operator*=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, 4>& operator*=(const vec<OtherType, 4> &other);

        FUNC_DECL vec<Type, 4>& operator/=(const vec<Type, 4> &other);
        template <typename Scalar> FUNC_DECL vec<Type, 4>& operator/=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, 4>& operator/=(const vec<OtherType, 4> &other);

        FUNC_DECL vec<Type, 4>& operator=(const vec<Type, 4> &other);
        template <typename Scalar> FUNC_DECL vec<Type, 4>& operator=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, 4>& operator=(const vec<OtherType, 4> &other);

        FUNC_DECL bool operator==(const vec<Type, 4> &other) const;
        template <typename Scalar> FUNC_DECL bool operator==(const Scalar &value) const;
        template <typename OtherType> FUNC_DECL bool operator==(const vec<OtherType, 4> &other) const;

        FUNC_DECL bool operator!=(const vec<Type, 4> &other) const {return !(*this == other);}
        template <typename Scalar> FUNC_DECL bool operator!=(const Scalar &value) const {return !(*this == value);}
        template <typename OtherType> FUNC_DECL bool operator!=(const vec<OtherType, 4> &other) const {return !(*this == other);}

        template <typename OtherType> FUNC_DECL operator vec<OtherType, 4>() const {return vec<OtherType, 4>(static_cast<OtherType>(x), static_cast<OtherType>(y), static_cast<OtherType>(z), static_cast<OtherType>(w)); }

        FUNC_DECL Type& operator[](uint32_t i);
        FUNC_DECL const Type& operator[](uint32_t i) const;

        FUNC_DECL vec<Type, 4> operator-() const {return vec<Type, 4>(-x,-y,-z,-w);}

        FUNC_DECL Type sumElements() const;
        FUNC_DECL Type length() const;
        FUNC_DECL Type sqLength() const;
    };
    //static_assert(alignof(vec<float, 4>) == 16);

}

#include "AML/vec/vec4.inl"