#pragma once

#include "AML/vec/vec.hpp"

//TODO (optional) try prefetching in operations: https://stackoverflow.com/questions/8460563/builtin-prefetch-how-much-does-it-read

namespace AML {

    template <typename Type, uint32_t Rows, uint32_t Coloumns>
    class mat;


    template <typename Type, uint32_t M, uint32_t N>
    FUNC_DECL mat<Type, M, N> operator+(const mat<Type, M, N> &v1, const mat<Type, M, N> &v2);

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_DECL mat<Type, M, N> operator-(const mat<Type, M, N> &v1, const mat<Type, M, N> &v2);

    template <typename Type, uint32_t M, uint32_t N, uint32_t K>
    FUNC_DECL mat<Type, M, K> operator*(const mat<Type, M, N> &v1, const mat<Type, M, K> &v2);
    template <typename Type, uint32_t M, uint32_t N, typename Scalar>
    FUNC_DECL mat<Type, M, N> operator*(const mat<Type, M, N> &v1, const Scalar &value);
    template <typename Type, uint32_t M, uint32_t N, typename Scalar>
    FUNC_DECL mat<Type, M, N> operator*(const Scalar &value, const mat<Type, M, N> &v1);

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_DECL vec<Type, M> operator*(const mat<Type, M, N> &m, const vec<Type, N> &v);

    template <typename Type, uint32_t M, uint32_t N, typename Scalar>
    FUNC_DECL mat<Type, M, N> operator/(const mat<Type, M, N> &v1, const Scalar &value);

    template <typename Type, uint32_t M, uint32_t N>
    FUNC_DECL mat<Type, M, N> transpose(const mat<Type, M, N> &m);      //General definition, optimization is possible using template specialization for specific M,N values

    template <typename Type, uint32_t N>
    FUNC_DECL Type determinant(const mat<Type, N, N> &m); //TODO

    template <typename Type, uint32_t N>
    FUNC_DECL mat<Type, N, N> inverse(const mat<Type, N, N> &m); //TODO

}

#include "AML/mat/mat4x4.hpp"
#include "AML/mat/mat.inl"