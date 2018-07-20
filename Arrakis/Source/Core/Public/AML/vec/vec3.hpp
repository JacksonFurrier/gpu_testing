#pragma once

#include "../setup.hpp"

namespace AML {

    template <typename Type>
    class vec<Type, 3> {    //vec3
        static const uint32_t dim = 3;
        using type = vec<Type, 3>;
        using value_type = Type;
    public:
        Type x,y,z;

        //Constructors
        FUNC_DECL CONSTEXPR_CTOR vec();
        FUNC_DECL CONSTEXPR_CTOR vec(const Type &value);
        FUNC_DECL CONSTEXPR_CTOR vec(const Type &x, const Type &y, const Type &z);
        template <class OtherType>
        FUNC_DECL CONSTEXPR_CTOR vec(const vec<OtherType, dim> &other) :
            x(static_cast<Type>(other.x)),
            y(static_cast<Type>(other.y)),
            z(static_cast<Type>(other.z))
            {}

        //Functions
        //FUNC_DECL value_type length() const;

        //Operators
        FUNC_DECL vec<Type, 3>& operator+=(const vec<Type, 3> &other);
        template <typename Scalar> FUNC_DECL vec<Type, 3>& operator+=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, 3>& operator+=(const vec<OtherType, 3> &other);

        FUNC_DECL vec<Type, 3>& operator-=(const vec<Type, 3> &other);
        template <typename Scalar> FUNC_DECL vec<Type, 3>& operator-=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, 3>& operator-=(const vec<OtherType, 3> &other);

        FUNC_DECL vec<Type, 3>& operator*=(const vec<Type, 3> &other);
        template <typename Scalar> FUNC_DECL vec<Type, 3>& operator*=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, 3>& operator*=(const vec<OtherType, 3> &other);

        FUNC_DECL vec<Type, 3>& operator/=(const vec<Type, 3> &other);
        template <typename Scalar> FUNC_DECL vec<Type, 3>& operator/=(const Scalar &value);
        template <typename OtherType> FUNC_DECL vec<Type, 3>& operator/=(const vec<OtherType, 3> &other);
    };

}

#include "vec3.inl"