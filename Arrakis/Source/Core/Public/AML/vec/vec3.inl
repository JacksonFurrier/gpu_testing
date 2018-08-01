
#include "AML/simd.h"

#include "AML/setup.hpp"
#include <cassert>

namespace AML {

    template <typename, uint32_t>
    class vec;

    //Constructors
    template <typename Type>
    FUNC_QUALIFIER CONSTEXPR_CTOR vec<Type, 3>::vec() : x(0), y(0), z(0) {}

    template <typename Type>
    FUNC_QUALIFIER CONSTEXPR_CTOR vec<Type, 3>::vec(const Type &value) : x(value), y(value), z(value) {}

    template <typename Type>
    FUNC_QUALIFIER CONSTEXPR_CTOR vec<Type, 3>::vec(const Type &x, const Type &y, const Type &z) : x(x), y(y), z(z) {}



    //template <class OtherType> vec(const vec<OtherType, dim> &other);

    //Functions
    //template <typename Type>
    //FUNC_DECL typename vec<Type, 3>::value_type vec<Type, 3>::length() const {}

    //Operators
    template <typename Type>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator+=(const vec<Type, 3> &other) {
        add<3, type>(&x, &x, &other.x);
        return *this;
    }

    template <typename Type>
    template <typename Scalar>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator+=(const Scalar &value) {
        //add<3>(&x, &x, &other.x);
        x += value; //TODO SIMD
        y += value;
        z += value;
        return *this;
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator+=(const vec<OtherType, 3> &other) {
        x += static_cast<Type>(other.x);
        y += static_cast<Type>(other.y);
        z += static_cast<Type>(other.z);
        return *this;
    }


    template <typename Type>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator-=(const vec<Type, 3> &other) {
        subtract<3, type>(&x, &x, &other.x);
        return *this;
    }

    template <typename Type>
    template <typename Scalar>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator-=(const Scalar &value) {
        //add<3>(&x, &x, &other.x);
        x -= value; //TODO SIMD
        y -= value;
        z -= value;
        return *this;
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator-=(const vec<OtherType, 3> &other) {
        x -= static_cast<Type>(other.x);
        y -= static_cast<Type>(other.y);
        z -= static_cast<Type>(other.z);
        return *this;
    }



    template <typename Type>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator*=(const vec<Type, 3> &other) {
        multiply<3, type>(&x, &x, &other.x);
        return *this;
    }

    template <typename Type>
    template <typename Scalar>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator*=(const Scalar &value) {
        //add<3>(&x, &x, &other.x);
        x *= value; //TODO SIMD
        y *= value;
        z *= value;
        return *this;
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator*=(const vec<OtherType, 3> &other) {
        x *= static_cast<Type>(other.x);
        y *= static_cast<Type>(other.y);
        z *= static_cast<Type>(other.z);
        return *this;
    }



    template <typename Type>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator/=(const vec<Type, 3> &other) {
        divide<3, type>(&x, &x, &other.x);
        return *this;
    }

    template <typename Type>
    template <typename Scalar>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator/=(const Scalar &value) {
        //add<3>(&x, &x, &other.x);
        x /= value; //TODO SIMD
        y /= value;
        z /= value;
        return *this;
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator/=(const vec<OtherType, 3> &other) {
        x /= static_cast<Type>(other.x);
        y /= static_cast<Type>(other.y);
        z /= static_cast<Type>(other.z);
        return *this;
    }


    template <typename Type>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator=(const vec<Type, 3> &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    template <typename Type>
    template <typename Scalar>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator=(const Scalar &value) {
        x = value;
        y = value;
        z = value;
        return *this;
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER vec<Type, 3>& vec<Type, 3>::operator=(const vec<OtherType, 3> &other) {
        x = static_cast<Type>(other.x);
        y = static_cast<Type>(other.y);
        z = static_cast<Type>(other.z);
        return *this;
    }


    template <typename Type>
    FUNC_QUALIFIER bool vec<Type, 3>::operator==(const vec<Type, 3> &other) const {
        return x == other.x && y == other.y && z == other.z;
    }

    template <typename Type>
    template <typename Scalar>
    FUNC_QUALIFIER bool vec<Type, 3>::operator==(const Scalar &value) const {
        return x == value && y == value && z == value;
    }

    template <typename Type>
    template <typename OtherType>
    FUNC_QUALIFIER bool vec<Type, 3>::operator==(const vec<OtherType, 3> &other) const {
        return x == static_cast<Type>(other.x) && y == static_cast<Type>(other.y) && z == static_cast<Type>(other.z);
    }


    template <typename Type>
    FUNC_QUALIFIER Type& vec<Type, 3>::operator[](uint32_t i) {
        #if USE_ASSERT
            assert(i >= 0 && i < 3);
        #endif
        return (&x)[i];
    }

    template <typename Type>
    FUNC_QUALIFIER const Type& vec<Type, 3>::operator[](uint32_t i) const {
        #if USE_ASSERT
            assert(i >= 0 && i < 3);
        #endif
        return (&x)[i];
    }

    template <typename Type>
    FUNC_QUALIFIER Type vec<Type, 3>::sumElements() const {
        return sum<3, type>(&x);
    }

    template <typename Type>
    FUNC_QUALIFIER Type vec<Type, 3>::sqLength() const {
        vec<Type, 3> v(*this * *this);
        return v.sumElements();
    }

    template <typename Type>
    FUNC_QUALIFIER Type vec<Type, 3>::length() const {
        return static_cast<Type>(sqrt(sqLength()));
    }


}