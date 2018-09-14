#pragma once

// A wrapper class for matrices which stores the inverse as well
// The operations are calculated on the inverse as well (eg. multiplication)
// Operations that cannot be applied to the inverse are disabled
// If an invmat is updated frequently, it is advised to call the Repair function
// it will restore a correct inverse, if the old one is not accurate enough

#include "Core/Public/AML/mat/mat.hpp"

namespace AML
{
template <typename Type, uint32_t N>
class invmat
{
    using type = invmat<Type, N>;
    using mattype = mat<Type, N, N>;
    using value_type = Type;
    mattype mMatrix;
    mattype mInverse;

  public:
    //Matrixes default initialize to Identity
    FUNC_DECL CONSTEXPR_CTOR invmat() = default;

    template <class mat, class inverse>
    FUNC_DECL CONSTEXPR_CTOR invmat(const mat& aMatrix, const inverse& aInverse)
      : mMatrix(aMatrix), mInverse(aInverse) {}

    template <class OtherType>
    FUNC_DECL CONSTEXPR_CTOR invmat(const invmat<OtherType, N>& aOther)
      : mMatrix(aOther.mMatrix), mInverse(aOther.mInverse) {}

    template <typename Scalar>
    FUNC_DECL type& operator*=(const Scalar& value) {
        mMatrix *= value;
        mInverse /= value;
        return *this;
    }

    template <typename Scalar>
    FUNC_DECL type& operator/=(const Scalar& value) {
        mMatrix /= value;
        mInverse *= value;
        return *this;
    }

    FUNC_DECL type& operator=(const type& other) {
        mMatrix = other;
        mInverse = other;
        return *this;
    }
    template <typename OtherType>
    FUNC_DECL type& operator=(const invmat<OtherType, N>& other) {
        mMatrix = other.mMatrix;
        mInverse = other.mInverse;
        return *this;
    }

    FUNC_DECL bool operator==(const type& other) const {
        return (mMatrix == other.mMatrix && mInverse == other.mInverse);
    }
    template <typename OtherType>
    FUNC_DECL bool operator==(const invmat<OtherType, N>& other) const {
        return (mMatrix == other.mMatrix && mInverse == other.mInverse);
    }

    FUNC_DECL bool operator!=(const type& other) const { return !(*this == other); }
    template <typename OtherType>
    FUNC_DECL bool operator!=(const invmat<OtherType, N>& other) const {
        return !(*this == other);
    }

    FUNC_DECL operator mattype() const { return mMatrix; }

    FUNC_DECL type operator-() const {
        type ret(-mMatrix, -mInverse);
        return ret;
    }

    FUNC_DECL void RecalcInvers() { mInverse = inverse(mMatrix); }
    FUNC_DECL Type CalculateAccuracy() const {
        mattype I;  //default constructed
        mattype m = mMatrix * mInverse;
        mattype vDiff = I - m;
        value_type vRet = 0;
        for (uint32_t i = 0; i < N; ++i) {
            vRet += sqLength(vDiff[i]);  //square sum of all elements in the matrix
        }
        return vRet;
    }
    FUNC_DECL void Repair() {
        type vNew = *this;
        vNew.RecalcInvers();
        if (vNew.CalculateAccuracy() < CalculateAccuracy())
            *this = vNew;
    }
};

template <typename Type, uint32_t N>
FUNC_DECL invmat<Type, N> operator*(const invmat<Type, N>& v1, const invmat<Type, N>& v2) {
    return invmat<Type, N>(v1.mMatrix * v2.mMatrix, v2.mInverse * v1.mInverse);
}
template <typename Type, uint32_t N, typename Scalar>
FUNC_DECL invmat<Type, N> operator*(const invmat<Type, N>& v1, const Scalar& value) {
    return invmat<Type, N>(v1.mMatrix * value, v1.mInverse / value);
}
template <typename Type, uint32_t N, typename Scalar>
FUNC_DECL invmat<Type, N> operator*(const Scalar& value, const invmat<Type, N>& v1) {
    return invmat<Type, N>(v1.mMatrix * value, v1.mInverse / value);
}

template <typename Type, uint32_t N>
FUNC_DECL vec<Type, N> operator*(const invmat<Type, N>& m, const vec<Type, N>& v) {
    return m.mMatrix * v;
}

template <typename Type, uint32_t N, typename Scalar>
FUNC_DECL invmat<Type, N> operator/(const invmat<Type, N>& v1, const Scalar& value) {
    return invmat<Type, N>(v1.mMatrix / value, v1.mInverse * value);
}

template <typename Type, uint32_t N>
FUNC_DECL invmat<Type, N> transpose(const invmat<Type, N>& m) {
    return invmat<Type, N>(transpose(m.mMatrix), transpose(m.mInverse));
}

template <typename Type, uint32_t N>
FUNC_DECL Type determinant(const invmat<Type, N>& m) {
    return determinant(m.mMatrix);
}

template <typename Type, uint32_t N>
FUNC_DECL invmat<Type, N> inverse(const invmat<Type, N>& m) {
    return invmat<Type, N>(m.mInverse, m.mMatrix);
}

}  // namespace AML

//#include "AML/mat/mat.inl"
//#include "AML/mat/mat4x4.hpp"