#pragma once

#include <emmintrin.h>
#include <cstdint>
#include <cmath>

#include "AML/setup.hpp"

#define TYPEREF_TO_REGTYPE(operation, regtype, res, lhs, rhs) operation(*reinterpret_cast<regtype*>(res), *reinterpret_cast<const regtype*>(lhs), *reinterpret_cast<const regtype*>(rhs))

//TODO use _mm_load_ps

namespace AML {

    constexpr uint32_t Get2Exponent(uint32_t n) {
        uint32_t ret = 1;
        while (ret << 1 < n) ret <<= 1;
        return ret;
    }


    template <typename Type, uint32_t count>
    struct SimdOperationBundle {
        using type = Type;
        static const uint32_t leftcount = Get2Exponent(count);
        using left = SimdOperationBundle<Type, leftcount>;
        using right = SimdOperationBundle<Type, count-leftcount>;
        static constexpr size_t requiredAlignment = std::max(left::requiredAlignment, right::requiredAlignment);    //aligment if a power of two, the larger number is always diviasble by the smaller

        static FUNC_DECL void add(type *res, const type *lhs, const type *rhs) { 
            left::add(res, lhs, rhs);
            right::add(res+leftcount, lhs+leftcount, rhs+leftcount);
        }

        static FUNC_DECL void subtract(type *res, const type *lhs, const type *rhs) { 
            left::subtract(res, lhs, rhs);
            right::subtract(res+leftcount, lhs+leftcount, rhs+leftcount);
        }

        static FUNC_DECL void multiply(type *res, const type *lhs, const type *rhs) { 
            left::multiply(res, lhs, rhs);
            right::multiply(res+leftcount, lhs+leftcount, rhs+leftcount);
        }

        static FUNC_DECL void divide(type *res, const type *lhs, const type *rhs) { 
            left::divide(res, lhs, rhs);
            right::divide(res+leftcount, lhs+leftcount, rhs+leftcount);
        }

        static FUNC_DECL type sum(const type *v) {
            return left::sum(v) + right::sum(v+leftcount);
        }

    };

    template <typename Type>
    struct SimdOperationBundle<Type, 1> {
        using type = Type;
        static constexpr size_t requiredAlignment = 1;

        static FUNC_DECL void add(type *res, const type *lhs, const type *rhs) { *res = *lhs + *rhs;}
        static FUNC_DECL void subtract(type *res, const type *lhs, const type *rhs) { *res = *lhs - *rhs;}
        static FUNC_DECL void multiply(type *res, const type *lhs, const type *rhs) { *res = *lhs * *rhs;}
        static FUNC_DECL void divide(type *res, const type *lhs, const type *rhs) { *res = *lhs / *rhs;}
        static FUNC_DECL type sum(const type *v) { return *v; }

    };

    template <>
    struct SimdOperationBundle<float, 4> {
        using type = float;
        using regtype = __m128;
        static const uint32_t count = 4;
        static constexpr size_t requiredAlignment = alignof(regtype);

        static FUNC_DECL void add(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_add_ps(lhs, rhs); }
        static FUNC_DECL void add(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(add, regtype, res, lhs, rhs); }

        static FUNC_DECL void subtract(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_sub_ps(lhs, rhs);}
        static FUNC_DECL void subtract(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(subtract, regtype, res, lhs, rhs); }

        static FUNC_DECL void multiply(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_mul_ps(lhs, rhs); }
        static FUNC_DECL void multiply(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(multiply, regtype, res, lhs, rhs); }

        static FUNC_DECL void divide(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_div_ps(lhs, rhs); }
        static FUNC_DECL void divide(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(divide, regtype, res, lhs, rhs); }

        static FUNC_DECL type sum(const type *v) { return (v[0] + v[1]) + (v[2] + v[3]); }      //TODO is SIMD (hadd) better?
    };

    template <>
    struct SimdOperationBundle<double, 2> {
        using type = double;
        using regtype = __m128d;
        static const uint32_t count = 2;
        static constexpr size_t requiredAlignment = alignof(regtype);

        static FUNC_DECL void add(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_add_pd(lhs, rhs); }
        static FUNC_DECL void add(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(add, regtype, res, lhs, rhs); }

        static FUNC_DECL void subtract(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_sub_pd(lhs, rhs); }
        static FUNC_DECL void subtract(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(subtract, regtype, res, lhs, rhs); }

        static FUNC_DECL void multiply(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_mul_pd(lhs, rhs); }
        static FUNC_DECL void multiply(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(multiply, regtype, res, lhs, rhs); }

        static FUNC_DECL void divide(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_div_pd(lhs, rhs); }
        static FUNC_DECL void divide(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(divide, regtype, res, lhs, rhs); }

        static FUNC_DECL type sum(const type *v) { return v[0] + v[1]; }
    };

    /*template <>
    struct SimdOperationBundle<uint32_t, 4> {
        using type = uint32_t;
        using regtype = __m128i;
        static const uint32_t count = 4;

        static FUNC_DECL void add(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_add_epi32(lhs, rhs); }
        static FUNC_DECL void add(type *res, const type *lhs, const type *rhs) { add(*(regtype*)(res), *(const regtype*)(lhs), *(const regtype*)(rhs)); }

        static FUNC_DECL void subtract(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_sub_epi32(lhs, rhs); }
        static FUNC_DECL void subtract(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(subtract, regtype, res, lhs, rhs) }

        static FUNC_DECL void multiply(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_mul_epu32(lhs, rhs); }
        static FUNC_DECL void multiply(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(multiply, regtype, res, lhs, rhs) }

        static FUNC_DECL void divide(regtype &res, const regtype &lhs, const regtype &rhs) {  }
        static FUNC_DECL void divide(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(divide, regtype, res, lhs, rhs) }
    };*/

    template <uint32_t count, typename ArrayType, typename Type>
    struct AssertAligment {
        static constexpr bool evaluate() {return alignof(ArrayType) > 0 && alignof(ArrayType) % SimdOperationBundle<Type, count>::requiredAlignment == 0;}
    };

    template <uint32_t count, typename ArrayType, typename Type>
    FUNC_DECL void add(Type *res, const Type *lhs, const Type *rhs) {
        static_assert(AssertAligment<count, ArrayType, Type>::evaluate());
        SimdOperationBundle<Type, count>::add(res, lhs, rhs);
    }

    template <uint32_t count, typename ArrayType, typename Type>
    FUNC_DECL void subtract(Type *res, const Type *lhs, const Type *rhs) {
        static_assert(AssertAligment<count, ArrayType, Type>::evaluate());
        SimdOperationBundle<Type, count>::subtract(res, lhs, rhs);
    }

    template <uint32_t count, typename ArrayType, typename Type>
    FUNC_DECL void multiply(Type *res, const Type *lhs, const Type *rhs) {
        static_assert(AssertAligment<count, ArrayType, Type>::evaluate());
        SimdOperationBundle<Type, count>::multiply(res, lhs, rhs);
    }
    
    template <uint32_t count, typename ArrayType, typename Type>
    FUNC_DECL void divide(Type *res, const Type *lhs, const Type *rhs) {
        static_assert(AssertAligment<count, ArrayType, Type>::evaluate());
        SimdOperationBundle<Type, count>::divide(res, lhs, rhs);
    }

    template <uint32_t count, typename ArrayType, typename Type>
    FUNC_DECL Type sum(const Type *v) {
        static_assert(AssertAligment<count, ArrayType, Type>::evaluate());
        return SimdOperationBundle<Type, count>::sum(v);
    }
}