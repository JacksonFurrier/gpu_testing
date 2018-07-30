#pragma once

#include "AML/setup.hpp"
#include "AML/simd.h"

namespace AML {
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

    /*template <typename Type, uint32_t N>
    FUNC_QUALIFIER Type determinant(const mat<Type, N, N> &m)
    {
        if constexpr (N == 1) {
            return m[0][0];
        }
        if constexpr (N == 2) {
            return m[0][0] * m[1][1] - m[1][0] * m[0][1];
        }
    }*/
}