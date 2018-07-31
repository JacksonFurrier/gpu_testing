#pragma once

#include "AML/setup.hpp"
#include "AML/simd.h"

namespace AML {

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
    FUNC_QUALIFIER mat<Type, M, K> operator*(const mat<Type, M, N> &v1, const mat<Type, M, K> &v2)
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
    FUNC_QUALIFIER mat<Type, M, N> transpose(const mat<Type, M, N> &m)
    {
        mat<Type, M, N> ret;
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
        }
        if constexpr (N == 2) {
            return m[0][0] * m[1][1] - m[1][0] * m[0][1];
        }
        if constexpr (N == 3) {
            return  +m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
                    -m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
                    +m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
        }
        //if constexpr (N == 4) {
            
        //}
        Type ret = 0;
        uint32_t a = 1;
        for (uint32_t i = 0; i < N; ++i) {
            mat<Type, N-1, N-1> m2;
            for (uint32_t y = 1; y < N; ++y) {
                for (uint32_t x = 0; x < i; ++x) m2[y-1][x]     = m[y][x];
                for (uint32_t x = i+1; x < N; ++x) m2[y-1][x-1] = m[y][x];
            }
            r += a * m[0][i] * determinant(m2);
            a -= 2*a;   //1,-1, 1,-1 ...
        }
        return ret;
    }
}