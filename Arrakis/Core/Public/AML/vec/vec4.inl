
#include "Core/Public/AML/simd.h"

#include "Core/Public/AML/setup.hpp"

#include <cassert>

namespace AML
{
//Constructors
template <typename Type>
FUNC_QUALIFIER CONSTEXPR_CTOR vec<Type, 4>::vec() : x(0), y(0), z(0), w(0) {
}

template <typename Type>
FUNC_QUALIFIER CONSTEXPR_CTOR vec<Type, 4>::vec(const Type& value)
  : x(value), y(value), z(value), w(value) {
}

template <typename Type>
FUNC_QUALIFIER CONSTEXPR_CTOR vec<Type, 4>::vec(const Type& x, const Type& y, const Type& z,
                                                const Type& w)
  : x(x), y(y), z(z), w(w) {
}

//template <class OtherType> vec(const vec<OtherType, dim> &other);

//Functions
//template <typename Type>
//FUNC_DECL typename vec<Type, 4>::value_type vec<Type, 4>::length() const {}

//Operators
template <typename Type>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator+=(const vec<Type, 4>& other) {
    add<4, type>(&x, &x, &other.x);
    return *this;
}

template <typename Type>
template <typename Scalar>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator+=(const Scalar& value) {
    //add<4>(&x, &x, &other.x);
    x += value;  //TODO SIMD
    y += value;
    z += value;
    w += value;
    return *this;
}

template <typename Type>
template <typename OtherType>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator+=(const vec<OtherType, 4>& other) {
    x += static_cast<Type>(other.x);
    y += static_cast<Type>(other.y);
    z += static_cast<Type>(other.z);
    w += static_cast<Type>(other.w);
    return *this;
}

template <typename Type>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator-=(const vec<Type, 4>& other) {
    subtract<4, type>(&x, &x, &other.x);
    //x -= static_cast<Type>(other.x);    //TODO
    //y -= static_cast<Type>(other.y);
    //z -= static_cast<Type>(other.z);
    //w -= static_cast<Type>(other.w);
    return *this;
}

template <typename Type>
template <typename Scalar>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator-=(const Scalar& value) {
    //add<4>(&x, &x, &other.x);
    x -= value;  //TODO SIMD
    y -= value;
    z -= value;
    w -= value;
    return *this;
}

template <typename Type>
template <typename OtherType>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator-=(const vec<OtherType, 4>& other) {
    x -= static_cast<Type>(other.x);
    y -= static_cast<Type>(other.y);
    z -= static_cast<Type>(other.z);
    w -= static_cast<Type>(other.w);
    return *this;
}

template <typename Type>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator*=(const vec<Type, 4>& other) {
    multiply<4, type>(&x, &x, &other.x);
    return *this;
}

template <typename Type>
template <typename Scalar>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator*=(const Scalar& value) {
    //add<4>(&x, &x, &other.x);
    x *= value;  //TODO SIMD
    y *= value;
    z *= value;
    w *= value;
    return *this;
}

template <typename Type>
template <typename OtherType>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator*=(const vec<OtherType, 4>& other) {
    x *= static_cast<Type>(other.x);
    y *= static_cast<Type>(other.y);
    z *= static_cast<Type>(other.z);
    w *= static_cast<Type>(other.w);
    return *this;
}

template <typename Type>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator/=(const vec<Type, 4>& other) {
    divide<4, type>(&x, &x, &other.x);
    /*x /= static_cast<Type>(other.x);
        y /= static_cast<Type>(other.y);
        z /= static_cast<Type>(other.z);
        w /= static_cast<Type>(other.w);*/
    return *this;
}

template <typename Type>
template <typename Scalar>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator/=(const Scalar& value) {
    //add<4>(&x, &x, &other.x);
    x /= value;  //TODO SIMD
    y /= value;
    z /= value;
    w /= value;
    return *this;
}

template <typename Type>
template <typename OtherType>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator/=(const vec<OtherType, 4>& other) {
    x /= static_cast<Type>(other.x);
    y /= static_cast<Type>(other.y);
    z /= static_cast<Type>(other.z);
    w /= static_cast<Type>(other.w);
    return *this;
}

template <typename Type>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator=(const vec<Type, 4>& other) {
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
    return *this;
}

template <typename Type>
template <typename Scalar>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator=(const Scalar& value) {
    x = value;
    y = value;
    z = value;
    w = value;
    return *this;
}

template <typename Type>
template <typename OtherType>
FUNC_QUALIFIER vec<Type, 4>& vec<Type, 4>::operator=(const vec<OtherType, 4>& other) {
    x = static_cast<Type>(other.x);
    y = static_cast<Type>(other.y);
    z = static_cast<Type>(other.z);
    w = static_cast<Type>(other.z);
    return *this;
}

template <typename Type>
FUNC_QUALIFIER bool vec<Type, 4>::operator==(const vec<Type, 4>& other) const {
    return x == other.x && y == other.y && z == other.z && w == other.w;
}

template <typename Type>
template <typename Scalar>
FUNC_QUALIFIER bool vec<Type, 4>::operator==(const Scalar& value) const {
    using T = typename std::common_type<Type, Scalar>::type;
    return static_cast<T>(x) == static_cast<T>(value) && static_cast<T>(y) == static_cast<T>(value)
           && static_cast<T>(z) == static_cast<T>(value)
           && static_cast<T>(w) == static_cast<T>(value);
}

template <typename Type>
template <typename OtherType>
FUNC_QUALIFIER bool vec<Type, 4>::operator==(const vec<OtherType, 4>& other) const {
    using T = typename std::common_type<Type, OtherType>::type;
    return x == static_cast<T>(other.x) && y == static_cast<T>(other.y)
           && z == static_cast<T>(other.z) && w == static_cast<T>(other.w);
}

template <typename Type>
FUNC_QUALIFIER Type& vec<Type, 4>::operator[](uint32_t i) {
#if USE_ASSERT
    assert(i >= 0 && i < 4);
#endif
    return (&x)[i];
}

template <typename Type>
FUNC_QUALIFIER const Type& vec<Type, 4>::operator[](uint32_t i) const {
#if USE_ASSERT
    assert(i >= 0 && i < 4);
#endif
    return (&x)[i];
}

template <typename Type>
FUNC_QUALIFIER Type vec<Type, 4>::sumElements() const {
    return sum<4, type>(&x);
}

template <typename Type>
FUNC_QUALIFIER Type vec<Type, 4>::sqLength() const {
    vec<Type, 4> v(*this * *this);
    return v.sumElements();
}

template <typename Type>
FUNC_QUALIFIER Type vec<Type, 4>::length() const {
    return static_cast<Type>(sqrt(sqLength()));
}

}  // namespace AML