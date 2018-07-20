
#include "../simd.h"

#include "../setup.hpp"

namespace AML {

    template <typename Type>
    using vec3 = vec<Type, 3>;


    //Constructors
    template <typename Type>
    FUNC_QUALIFIER CONSTEXPR_CTOR vec3<Type>::vec() : x(), y(), z() {}

    template <typename Type>
    FUNC_QUALIFIER CONSTEXPR_CTOR vec3<Type>::vec(const Type &value) : x(value), y(value), z(value) {}

    template <typename Type>
    FUNC_QUALIFIER CONSTEXPR_CTOR vec3<Type>::vec(const Type &x, const Type &y, const Type &z) : x(x), y(y), z(z) {}



    //template <class OtherType> vec(const vec<OtherType, dim> &other);

    //Functions
    //template <typename Type>
    //FUNC_DECL typename vec3<Type>::value_type vec3<Type>::length() const {}

    //Operators
    template <typename Type>
    FUNC_QUALIFIER vec3<Type>& vec3<Type>::operator+=(const vec3<Type> &other) {
        add<3>(&x, &x, &other.x);
        return *this;
    }

}