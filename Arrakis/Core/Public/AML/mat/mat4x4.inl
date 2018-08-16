
#include "AML/simd.h"

#include "AML/setup.hpp"
#include <cassert>

namespace AML {

    template <typename Type>
    FUNC_QUALIFIER CONSTEXPR_CTOR mat<Type, 4, 4>::mat() : mRows{
        rowtype(1,0,0,0),
        rowtype(0,1,0,0),
        rowtype(0,0,1,0),
        rowtype(0,0,0,1)
    } {}

    template <typename Type>
    FUNC_QUALIFIER CONSTEXPR_CTOR mat<Type, 4, 4>::mat( const Type &a00, const Type &a01, const Type &a02, const Type &a03,
                                                        const Type &a10, const Type &a11, const Type &a12, const Type &a13,
                                                        const Type &a20, const Type &a21, const Type &a22, const Type &a23,
                                                        const Type &a30, const Type &a31, const Type &a32, const Type &a33)
                                                        : mRows{
                                                            rowtype(a00, a01, a02, a03),
                                                            rowtype(a10, a11, a12, a13),
                                                            rowtype(a20, a21, a22, a23),
                                                            rowtype(a30, a31, a32, a33)
                                                        } {}


    template <typename Type>
    FUNC_QUALIFIER typename mat<Type, 4, 4>::rowtype& mat<Type, 4, 4>::operator[](uint32_t i) {
        #if USE_ASSERT
            assert(i >= 0 && i < 4);
        #endif
        return mRows[i];
    }

    template <typename Type>
    FUNC_QUALIFIER const typename mat<Type, 4, 4>::rowtype& mat<Type, 4, 4>::operator[](uint32_t i) const {
        #if USE_ASSERT
            assert(i >= 0 && i < 4);
        #endif
        return mRows[i];
    }

    template <typename Type>
    FUNC_QUALIFIER mat<Type, 4, 4>& mat<Type, 4, 4>::operator+=(const mat<Type, 4, 4> &other) {
        mRows[0] += other.mRows[0];
        mRows[1] += other.mRows[1];
        mRows[2] += other.mRows[2];
        mRows[3] += other.mRows[3];
        return *this;
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER mat<Type, 4, 4>& mat<Type, 4, 4>::operator+=(const mat<OtherType, 4, 4> &other) {
        mRows[0] += static_cast<rowtype>(other[0]);
        mRows[1] += static_cast<rowtype>(other[1]);
        mRows[2] += static_cast<rowtype>(other[2]);
        mRows[3] += static_cast<rowtype>(other[3]);
        return *this;
    }

    template <typename Type>
    FUNC_QUALIFIER mat<Type, 4, 4>& mat<Type, 4, 4>::operator-=(const mat<Type, 4, 4> &other) {
        mRows[0] -= other.mRows[0];
        mRows[1] -= other.mRows[1];
        mRows[2] -= other.mRows[2];
        mRows[3] -= other.mRows[3];
        return *this;
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER mat<Type, 4, 4>& mat<Type, 4, 4>::operator-=(const mat<OtherType, 4, 4> &other) {
        mRows[0] -= static_cast<rowtype>(other[0]);
        mRows[1] -= static_cast<rowtype>(other[1]);
        mRows[2] -= static_cast<rowtype>(other[2]);
        mRows[3] -= static_cast<rowtype>(other[3]);
        return *this;
    }

    template <typename Type>
    FUNC_QUALIFIER mat<Type, 4, 4> mat<Type, 4, 4>::mul(const mat<Type, 4, 4> &other) const
    {
        //https://stackoverflow.com/questions/18499971/efficient-4x4-matrix-multiplication-c-vs-assembly
        using row = mat<Type, 4, 4>::rowtype;
        mat<Type, 4, 4> ret;
        for (uint32_t i = 0; i < 4; ++i) {
            ret[i] = other[0]*row(mRows[i][0])
                    +other[1]*row(mRows[i][1])
                    +other[2]*row(mRows[i][2])
                    +other[3]*row(mRows[i][3]);
        }
        return ret;
    }

    template <typename Type>
    FUNC_QUALIFIER mat<Type, 4, 4>& mat<Type, 4, 4>::operator*=(const mat<Type, 4, 4> &other) {
        *this = *this * other; //TODO can it be better?
        return *this;
    }

    template <typename Type>
    template <typename Scalar>
    FUNC_QUALIFIER mat<Type, 4, 4>& mat<Type, 4, 4>::operator*=(const Scalar &value) {
        mRows[0] *= value;
        mRows[1] *= value;
        mRows[2] *= value;
        mRows[3] *= value;
        return *this;
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER mat<Type, 4, 4>& mat<Type, 4, 4>::operator*=(const mat<OtherType, 4, 4> &other) {
        using row = mat<Type, 4, 4>::rowtype;
        mat<Type, 4, 4> ret;
        for (uint32_t i = 0; i < 4; ++i) {
            ret[i] = row(other[0])*row(mRows[i][0])
                    +row(other[1])*row(mRows[i][1])
                    +row(other[2])*row(mRows[i][2])
                    +row(other[3])*row(mRows[i][3]);
        }
        *this = ret;
        return *this;
    }

    template <typename Type>
    FUNC_QUALIFIER mat<Type, 4, 4>& mat<Type, 4, 4>::operator=(const mat<Type, 4, 4> &other) {
        mRows[0] = other.mRows[0];
        mRows[1] = other.mRows[1];
        mRows[2] = other.mRows[2];
        mRows[3] = other.mRows[3];
        return *this;
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER mat<Type, 4, 4>& mat<Type, 4, 4>::operator=(const mat<OtherType, 4, 4> &other) {
        mRows[0] = static_cast<rowtype>(other[0]);
        mRows[1] = static_cast<rowtype>(other[1]);
        mRows[2] = static_cast<rowtype>(other[2]);
        mRows[3] = static_cast<rowtype>(other[3]);
        return *this;
    }

    template <typename Type>
    FUNC_QUALIFIER bool mat<Type, 4, 4>::operator==(const mat<Type, 4, 4> &other) const {
        return mRows[0] == other.mRows[0] && mRows[1] == other.mRows[1] && mRows[2] == other.mRows[2] && mRows[3] == other.mRows[3];
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER bool mat<Type, 4, 4>::operator==(const mat<OtherType, 4, 4> &other) const {
        return mRows[0] == static_cast<rowtype>(other[0])
            && mRows[1] == static_cast<rowtype>(other[1])
            && mRows[2] == static_cast<rowtype>(other[2])
            && mRows[3] == static_cast<rowtype>(other[3]);
    }
}