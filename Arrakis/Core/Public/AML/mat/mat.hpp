#pragma once

#include "Core/Public/AML/vec/vec.hpp"

//TODO (optional) try prefetching in operations: https://stackoverflow.com/questions/8460563/builtin-prefetch-how-much-does-it-read

namespace AML
{
template <typename Type, uint32_t Rows, uint32_t Coloumns>
class glmat
{
    static_assert(Rows > 0 && Coloumns > 0);
    using coloumntype = vec<
      Type,
      Rows>;  //Matrix is stored in rows instead of coloumns to accelerate mat-vec multiplications
    static const uint32_t rows = Rows;
    static const uint32_t coloumns = Coloumns;
    using type = glmat<Type, Rows, Coloumns>;
    using value_type = Type;

  public:
    coloumntype mColoumns[rows];  //Glsl uses coloumn-major order
};

template <typename Type, uint32_t Rows, uint32_t Coloumns>
class mat
{
    static_assert(Rows > 0 && Coloumns > 0);
    using rowtype = vec<
      Type,
      Coloumns>;  //Matrix is stored in rows instead of coloumns to accelerate mat-vec multiplications
    static const uint32_t rows = Rows;
    static const uint32_t coloumns = Coloumns;
    using type = mat<Type, Rows, Coloumns>;
    using value_type = Type;
    rowtype mRows[rows];

  public:
    FUNC_DECL CONSTEXPR_CTOR mat();

    //FUNC_DECL CONSTEXPR_CTOR mat(const Type values[rows*coloumns]);
    template <typename... Args,
              typename = typename std::enable_if<sizeof...(Args) == Rows * Coloumns - 1>::type>
    FUNC_DECL CONSTEXPR_CTOR mat(const Type& first,
                                 Args&&... args) {  //To match the behaviour of specialized types
        static_assert(sizeof...(Args) == Rows * Coloumns - 1);
        uint32_t ind = 0;
        ((*this)[ind / coloumns][ind % coloumns] = first, ind++);
        (((*this)[ind / coloumns][ind % coloumns] = std::forward<Args>(args), ind++),
         ...);  //the [] operator will assert
        //assert(ind == rows * coloumns); //all values should be set
    }

    template <class OtherType>
    FUNC_DECL CONSTEXPR_CTOR mat(const mat<OtherType, rows, coloumns>& other) {
        for (uint32_t i = 0; i < rows; ++i) {
            mRows[i] = static_cast<rowtype>(other[i]);
        }
    }

    FUNC_DECL type& operator+=(const type& other);
    template <typename OtherType>
    FUNC_DECL type& operator+=(const mat<OtherType, Rows, Coloumns>& other);

    FUNC_DECL type& operator-=(const type& other);
    template <typename OtherType>
    FUNC_DECL type& operator-=(const mat<OtherType, Rows, Coloumns>& other);

    //FUNC_DECL type& operator*=(const type &other);
    template <typename Scalar>
    FUNC_DECL type& operator*=(const Scalar& value);
    //template <typename OtherType> FUNC_DECL type& operator*=(const mat<OtherType, Rows, Coloumns> &other);
    //FUNC_DECL type mul(const mat<Type, Rows, Coloumns> &other) const;

    template <typename Scalar>
    FUNC_DECL type& operator/=(const Scalar& value);

    FUNC_DECL type& operator=(const type& other);
    template <typename OtherType>
    FUNC_DECL type& operator=(const mat<OtherType, Rows, Coloumns>& other);

    FUNC_DECL bool operator==(const type& other) const;
    template <typename OtherType>
    FUNC_DECL bool operator==(const mat<OtherType, Rows, Coloumns>& other) const;

    FUNC_DECL bool operator!=(const type& other) const { return !(*this == other); }
    template <typename OtherType>
    FUNC_DECL bool operator!=(const mat<OtherType, Rows, Coloumns>& other) const {
        return !(*this == other);
    }

    FUNC_DECL rowtype& operator[](uint32_t i);
    FUNC_DECL const rowtype& operator[](uint32_t i) const;

    FUNC_DECL type operator-() const {
        type ret;
        for (uint32_t i = 0; i < rows; ++i) {
            ret[i] = -mRows[i];
        }
        return ret;
    }
};

template <typename Type, uint32_t M, uint32_t N>
FUNC_DECL mat<Type, M, N> operator+(const mat<Type, M, N>& v1, const mat<Type, M, N>& v2);

template <typename Type, uint32_t M, uint32_t N>
FUNC_DECL mat<Type, M, N> operator-(const mat<Type, M, N>& v1, const mat<Type, M, N>& v2);

template <typename Type, uint32_t M, uint32_t N, uint32_t K>
FUNC_DECL mat<Type, M, K> operator*(const mat<Type, M, N>& v1, const mat<Type, N, K>& v2);
template <typename Type, uint32_t M, uint32_t N, typename Scalar>
FUNC_DECL mat<Type, M, N> operator*(const mat<Type, M, N>& v1, const Scalar& value);
template <typename Type, uint32_t M, uint32_t N, typename Scalar>
FUNC_DECL mat<Type, M, N> operator*(const Scalar& value, const mat<Type, M, N>& v1);

template <typename Type, uint32_t M, uint32_t N>
FUNC_DECL vec<Type, M> operator*(const mat<Type, M, N>& m, const vec<Type, N>& v);

template <typename Type, uint32_t M, uint32_t N, typename Scalar>
FUNC_DECL mat<Type, M, N> operator/(const mat<Type, M, N>& v1, const Scalar& value);

template <typename Type, uint32_t M, uint32_t N>
FUNC_DECL mat<Type, N, M> transpose(
  const mat<Type, M, N>&
    m);  //General definition, optimization is possible using template specialization for specific M,N values

template <typename Type, uint32_t N>
FUNC_DECL Type determinant(const mat<Type, N, N>& m);

template <typename Type, uint32_t N>
FUNC_DECL mat<Type, N, N> inverse(const mat<Type, N, N>& m);

template <uint32_t SM, uint32_t SN, typename Type, uint32_t M, uint32_t N>
FUNC_DECL mat<Type, SM, SN> submatrix(const mat<Type, M, N>& m, uint32_t row, uint32_t col);

template <uint32_t SM, uint32_t SN, typename Type, uint32_t M, uint32_t N>
FUNC_DECL void setsubmatrix(mat<Type, M, N>& m, uint32_t row, uint32_t col,
                            const mat<Type, SM, SN>& from);

template <typename Type, uint32_t M, uint32_t N>
FUNC_DECL glmat<Type, M, N> ConvertToGl(const mat<Type, M, N>& m);

template <typename Type, uint32_t M, uint32_t N, uint32_t K,
          typename = typename std::enable_if<(K <= M)>::type>
FUNC_DECL void SetColoumn(mat<Type, M, N>& m, const vec<Type, K>& v, uint32_t aColoumnIndex) {
    for (uint32_t i = 0; i < K; ++i) {
        m[i][aColoumnIndex] = v[i];
    }
}

template <typename Type, uint32_t M, uint32_t N, uint32_t K,
          typename = typename std::enable_if<(K <= N)>::type>
FUNC_DECL void SetRow(mat<Type, M, N>& m, const vec<Type, K>& v, uint32_t aRowIndex) {
    for (uint32_t i = 0; i < K; ++i) {
        m[aRowIndex][i] = v[i];
    }
}

}  // namespace AML

#include "Core/Public/AML/mat/mat.inl"
#include "Core/Public/AML/mat/mat4x4.hpp"