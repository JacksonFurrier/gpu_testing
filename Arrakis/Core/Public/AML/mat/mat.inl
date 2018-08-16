#pragma once

#include "AML/setup.hpp"
#include "AML/simd.h"

namespace AML {

    //Member functions

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER CONSTEXPR_CTOR mat<Type, M, N>::mat()
    {
        for (uint32_t i = 0; i < M; ++i) {
            mRows[i] = rowtype(0);
            if (i < N) mRows[i][i] = 1;
        }
    }

    /*template <typename Type, uint32_t M, uint32_t N
    FUNC_QUALIFIER CONSTEXPR_CTOR mat<Type, M, N>::mat(const Type values[rows*coloumns])
    {
        for (uint32_t i = 0; i < M; ++i) {
            for (uint32_t j = 0; j < N; ++j) {
                mRows[i][j] = values[i*N + j];
            }
        }
    }*/

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER typename mat<Type, M, N>::rowtype& mat<Type, M, N>::operator[](uint32_t i) {
        #if USE_ASSERT
            assert(i >= 0 && i < M);
        #endif
        return mRows[i];
    }

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER const typename mat<Type, M, N>::rowtype& mat<Type, M, N>::operator[](uint32_t i) const {
        #if USE_ASSERT
            assert(i >= 0 && i < M);
        #endif
        return mRows[i];
    }

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER mat<Type, M, N>& mat<Type, M, N>::operator+=(const mat<Type, M, N> &other) {
        for (uint32_t i = 0; i < M; ++i) mRows[i] += other.mRows[i];
        return *this;
    }

    template <typename Type, uint32_t M, uint32_t N>
    template <typename OtherType>
    FUNC_QUALIFIER mat<Type, M, N>& mat<Type, M, N>::operator+=(const mat<OtherType, M, N> &other) {
        for (uint32_t i = 0; i < M; ++i) mRows[i] += static_cast<rowtype>(other[i]);
        return *this;
    }

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER mat<Type, M, N>& mat<Type, M, N>::operator-=(const mat<Type, M, N> &other) {
        for (uint32_t i = 0; i < M; ++i) mRows[i] -= other.mRows[i];
        return *this;
    }

    template <typename Type, uint32_t M, uint32_t N>
    template <typename OtherType>
    FUNC_QUALIFIER mat<Type, M, N>& mat<Type, M, N>::operator-=(const mat<OtherType, M, N> &other) {
        for (uint32_t i = 0; i < M; ++i) mRows[i] -= static_cast<rowtype>(other[i]);
        return *this;
    }


    template <typename Type, uint32_t M, uint32_t N>
    template <typename Scalar>
    FUNC_QUALIFIER mat<Type, M, N>& mat<Type, M, N>::operator*=(const Scalar &value) {
        for (uint32_t i = 0; i < M; ++i) mRows[i] *= value;
        return *this;
    }

    template <typename Type, uint32_t M, uint32_t N>
    template <typename Scalar>
    FUNC_QUALIFIER mat<Type, M, N>& mat<Type, M, N>::operator/=(const Scalar &value) {
        for (uint32_t i = 0; i < M; ++i) mRows[i] /= value;
        return *this;
    }


    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER mat<Type, M, N>& mat<Type, M, N>::operator=(const mat<Type, M, N> &other) {
        for (uint32_t i = 0; i < M; ++i) mRows[i] = other.mRows[i];
        return *this;
    }

    template <typename Type, uint32_t M, uint32_t N>
    template <typename OtherType>
    FUNC_QUALIFIER mat<Type, M, N>& mat<Type, M, N>::operator=(const mat<OtherType, M, N> &other) {
        for (uint32_t i = 0; i < M; ++i) mRows[i] = static_cast<rowtype>(other[i]);
        return *this;
    }

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER bool mat<Type, M, N>::operator==(const mat<Type, M, N> &other) const {
        for (uint32_t i = 0; i < M; ++i) if (mRows[i] != other.mRows[i]) return false;
        return true;
    }

    template <typename Type, uint32_t M, uint32_t N>
    template <typename OtherType>
    FUNC_QUALIFIER bool mat<Type, M, N>::operator==(const mat<OtherType, M, N> &other) const {
        for (uint32_t i = 0; i < M; ++i) if (mRows[i] != static_cast<rowtype>(other[i])) return false;
        return true;
    }


    //Functions


    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER mat<Type, M, N> operator+(const mat<Type, M, N> &v1, const mat<Type, M, N> &v2)
    {
        mat<Type, M, N> ret = v1;
        ret += v2;
        return ret;
    }

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER mat<Type, M, N> operator-(const mat<Type, M, N> &v1, const mat<Type, M, N> &v2)
    {
        mat<Type, M, N> ret = v1;
        ret -= v2;
        return ret;
    }

    template <typename Type, uint32_t M, uint32_t N, uint32_t K>
    FUNC_QUALIFIER mat<Type, M, K> operator*(const mat<Type, M, N> &v1, const mat<Type, N, K> &v2)
    {
        if constexpr (N == 4 && M == 4 && K == 4) {
            return v1.mul(v2);
        } else {
            mat<Type, M, K> ret;
            for (uint32_t i = 0; i < M; ++i) { //General solution
                for (uint32_t j = 0; j < K; ++j) {
                    ret[i][j] = 0;
                    for (uint32_t k = 0; k < N; ++k) {
                        ret[i][j] += v1[i][k] * v2[k][j];
                    }
                }
            }
            return ret;
        }
    }
    template <typename Type, uint32_t M, uint32_t N, typename Scalar>
    FUNC_QUALIFIER mat<Type, M, N> operator*(const mat<Type, M, N> &v1, const Scalar &value)
    {
        mat<Type, M, N> ret = v1;
        ret *= value;
        return ret;
    }
    template <typename Type, uint32_t M, uint32_t N, typename Scalar>
    FUNC_QUALIFIER mat<Type, M, N> operator*(const Scalar &value, const mat<Type, M, N> &v1)
    {
        mat<Type, M, N> ret = v1;
        ret *= value;
        return ret;
    }

    template <typename Type, uint32_t M, uint32_t N, typename Scalar>
    FUNC_QUALIFIER mat<Type, M, N> operator/(const mat<Type, M, N> &v1, const Scalar &value)
    {
        mat<Type, M, N> ret = v1;
        ret /= value;
        return ret;
    }


    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER mat<Type, N, M> transpose(const mat<Type, M, N> &m)
    {
        mat<Type, N, M> ret;
        for (uint32_t i = 0; i < N; ++i) {
            for (uint32_t j = 0; j < M; ++j) {
                ret[i][j] = m[j][i];
            }
        }
        return ret;
    }

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_QUALIFIER vec<Type, M> operator*(const mat<Type, M, N> &m, const vec<Type, N> &v)
    {
        vec<Type, M> ret;
        for (uint32_t i = 0; i < M; ++i) {
            vec<Type, N> r = m[i] * v;  //m[i] is the ith row of m
            ret[i] = r.sumElements();
        }
        return ret;
    }

    template <typename Type, uint32_t N>
    FUNC_QUALIFIER Type determinant(const mat<Type, N, N> &m)
    {
        if constexpr (N == 1) {
            return m[0][0];
        } else if constexpr (N == 2) {
            return m[0][0] * m[1][1] - m[1][0] * m[0][1];
        } else if constexpr (N == 3) {
            return  +m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
                    -m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
                    +m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
        } else {
            //if constexpr (N == 4) {
                
            //}
            Type ret = 0;
            int32_t a = 1;
            for (uint32_t i = 0; i < N; ++i) {
                mat<Type, N-1, N-1> m2;
                for (uint32_t y = 1; y < N; ++y) {
                    for (uint32_t x = 0; x < i; ++x) m2[y-1][x]     = m[y][x];
                    for (uint32_t x = i+1; x < N; ++x) m2[y-1][x-1] = m[y][x];
                }
                ret += a * m[0][i] * determinant(m2);
                a -= 2*a;   //1,-1, 1,-1 ...
            }
            return ret;
        }
    }

    template <uint32_t SM, uint32_t SN, typename Type, uint32_t M, uint32_t N>
    FUNC_DECL mat<Type, SM, SN> submatrix(const mat<Type, M, N> &m, uint32_t row, uint32_t col)
    {
        mat<Type, SM, SN> ret;
        for (uint32_t i = 0; i < SM; ++i) {
            for (uint32_t j = 0; j < SN; ++j) {
                ret[i][j] = m[i+row][j+col];
            }
        }
        return ret;
    }

    template <uint32_t SM, uint32_t SN, typename Type, uint32_t M, uint32_t N>
    FUNC_DECL void setsubmatrix(mat<Type, M, N> &m, uint32_t row, uint32_t col, const mat<Type, SM, SN> &from)
    {
        for (uint32_t i = 0; i < SM; ++i) {
            for (uint32_t j = 0; j < SN; ++j) {
                m[i+row][j+col] = from[i][j];
            }
        }
    }

    template <typename Type, uint32_t N>
    FUNC_DECL mat<Type, N, N> inverse(const mat<Type, N, N> &m) //General definition
    {
        if constexpr (N == 1) {
            mat<Type, N, N> ret;
            ret[0][0] = static_cast<Type>(1)/m[0][0];
            return ret;
        } else if constexpr (N == 2) {
            mat<Type, N, N> ret = mat<Type, N, N>(
                m[1][1], -m[0][1],
                -m[1][0], m[0][0]
            ) / determinant(m);
            return ret;
        } else {
            constexpr uint32_t M = N/2;
            constexpr uint32_t K = N-M;
            mat<Type, M, M> A = submatrix<M,M>(m, 0, 0);
            mat<Type, M, K> B = submatrix<M,K>(m, 0, M);
            mat<Type, K, M> C = submatrix<K,M>(m, M, 0);
            mat<Type, K, K> D = submatrix<K,K>(m, M, M);
            auto invA = inverse(A);
            auto invD_CiAB = inverse(D-C*invA*B);
            auto iABinvD_CiAB = invA*B*invD_CiAB;
            auto iABinvD_CiABCA = iABinvD_CiAB*C*invA;
            mat<Type, N, N> ret;
            setsubmatrix<M,M>(ret, 0, 0, invA + iABinvD_CiABCA);
            setsubmatrix<M,K>(ret, 0, M, -iABinvD_CiAB);
            setsubmatrix<K,M>(ret, M, 0, -invD_CiAB*C*invA);
            setsubmatrix<K,K>(ret, M, M, invD_CiAB);
            return ret;
        }
    }
}