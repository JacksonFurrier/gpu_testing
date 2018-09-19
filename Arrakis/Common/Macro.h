#pragma once

#define _ARRAKIS_INNER_STR(x) #x
#define ARRAKIS_STR(x) _ARRAKIS_INNER_STR(x)

#ifdef ARRAKIS_CLANG
#    define ARRAKIS_PRAGMA(expr) _Pragma(ARRAKIS_STR(expr))
#else
#    error "Unsupported"
#endif
