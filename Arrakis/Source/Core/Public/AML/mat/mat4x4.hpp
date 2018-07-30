#pragma once

#include "AML/setup.hpp"
#include "AML/vec/vec.hpp"

namespace AML {

    template <typename Type, uint32_t Rows, uint32_t Coloumns>
    class mat;

    template <typename Type>
    class mat<Type, 4, 4> {
        using rowtype = vec<Type, 4>;   //Matrix is stored in rows instead of coloumns to accelerate mat-vec multiplications
        static const uint32_t rows = 4;
        static const uint32_t coloumns = 4;
        using type = mat<Type, 4, 4>;
        using value_type = Type;
        rowtype mRows[coloumns];
    public:
        FUNC_DECL CONSTEXPR_CTOR mat();

        FUNC_DECL CONSTEXPR_CTOR mat(   const Type &a00, const Type &a01, const Type &a02, const Type &a03,
                                        const Type &a10, const Type &a11, const Type &a12, const Type &a13,
                                        const Type &a20, const Type &a21, const Type &a22, const Type &a23,
                                        const Type &a30, const Type &a31, const Type &a32, const Type &a33);

        template <class OtherType>
        FUNC_DECL CONSTEXPR_CTOR mat(const mat<OtherType, rows, coloumns> &other) : mRows{
            static_cast<rowtype>(other[0]),
            static_cast<rowtype>(other[1]),
            static_cast<rowtype>(other[2]),
            static_cast<rowtype>(other[3])
        } {}

        FUNC_DECL type& operator+=(const type &other);
        template <typename OtherType> FUNC_DECL type& operator+=(const mat<OtherType, 4, 4> &other);

        FUNC_DECL type& operator-=(const type &other);
        template <typename OtherType> FUNC_DECL type& operator-=(const mat<OtherType, 4, 4> &other);

        FUNC_DECL type& operator*=(const type &other);
        template <typename Scalar> FUNC_DECL type& operator*=(const Scalar &value);
        template <typename OtherType> FUNC_DECL type& operator*=(const mat<OtherType, 4, 4> &other);
        FUNC_DECL type operator*(const mat<Type, 4, 4> &other);

        //FUNC_DECL type& operator/=(const type &other);
        //template <typename Scalar> FUNC_DECL type& operator/=(const Scalar &value);
        //template <typename OtherType> FUNC_DECL type& operator/=(const mat<OtherType, 4, 4> &other);

        FUNC_DECL type& operator=(const type &other);
        template <typename OtherType> FUNC_DECL type& operator=(const mat<OtherType, 4, 4> &other);

        FUNC_DECL bool operator==(const type &other) const;
        template <typename OtherType> FUNC_DECL bool operator==(const mat<OtherType, 4, 4> &other) const;

        FUNC_DECL bool operator!=(const type &other) const {return !(*this == other);}
        template <typename OtherType> FUNC_DECL bool operator!=(const mat<OtherType, 4, 4> &other) const {return !(*this == other);}

        FUNC_DECL rowtype& operator[](uint32_t i);
        FUNC_DECL const rowtype& operator[](uint32_t i) const;

        FUNC_DECL type operator-() const {
            type ret;
            ret[0] = -mRows[0];
            ret[1] = -mRows[1];
            ret[2] = -mRows[2];
            ret[3] = -mRows[3];
            return ret;
        }
    };
}

#include "AML/mat/mat4x4.inl"