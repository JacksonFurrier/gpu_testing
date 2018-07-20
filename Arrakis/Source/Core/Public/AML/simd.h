#pragma once

#include <emmintrin.h>
#include <cstdint>
#include <cmath>

#include "setup.hpp"

#define TYPEREF_TO_REGTYPE(operation, regtype, res, lhs, rhs) operation(*(regtype*)(res), *(const regtype*)(lhs), *(const regtype*)(rhs));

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

        static FUNC_DECL void add(type *res, const type *lhs, const type *rhs) { 
            left::add(res, lhs, rhs);
            right::add(res+leftcount, lhs+leftcount, rhs+leftcount);
        }

    };

    template <typename Type>
    struct SimdOperationBundle<Type, 1> {
        using type = Type;

        static FUNC_DECL void add(type *res, const type *lhs, const type *rhs) { *res = *lhs + *rhs;}

    };

    template <>
    struct SimdOperationBundle<float, 4> {
        using type = float;
        using regtype = __m128;
        static const uint32_t count = 4;

        static FUNC_DECL void add(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_add_ps(lhs, rhs); }
        static FUNC_DECL void add(type *res, const type *lhs, const type *rhs) { TYPEREF_TO_REGTYPE(add, regtype, res, lhs, rhs) }
    };

    template <>
    struct SimdOperationBundle<uint32_t, 4> {
        using type = uint32_t;
        using regtype = __m128i;
        static const uint32_t count = 4;

        static FUNC_DECL void add(regtype &res, const regtype &lhs, const regtype &rhs) { res = _mm_add_epi32(lhs, rhs); }
        static FUNC_DECL void add(type *res, const type *lhs, const type *rhs) { add(*(regtype*)(res), *(const regtype*)(lhs), *(const regtype*)(rhs)); }
    };

    template <uint32_t count, typename Type>
    FUNC_DECL void add(Type *res, const Type *lhs, const Type *rhs) {
        SimdOperationBundle<Type, count>::add(res, lhs, rhs);
    }

}