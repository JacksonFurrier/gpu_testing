#pragma once

#include <cstdint>

#define FUNC_DECL inline

#define FUNC_QUALIFIER inline
#define CONSTEXPR_CTOR

#ifndef USE_ASSERT
    #ifdef DEBUG
        #define USE_ASSERT true
    #else
        #define USE_ASSERT false
    #endif
#endif