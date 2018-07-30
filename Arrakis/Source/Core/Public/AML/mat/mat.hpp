#pragma once

namespace AML {

    template <typename Type, uint32_t Rows, uint32_t Coloumns>
    class mat;

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_DECL mat<Type, N, M> transpose(const mat<Type, M, N> &m);      //General definition, optimization is possible using template specialization for specific M,N values

    template <typename Type, uint32_t N>
    FUNC_DECL Type determinant(const mat<Type, N, N> &m);

    template <typename Type, uint32_t N>
    FUNC_DECL mat<Type, N, N> inverse(const mat<Type, N, N> &m);

}

#include "AML/mat/mat4x4.hpp"
#include "AML/mat/mat.inl"