#pragma once

#include "Common/Macro.h"

#if defined(ARRAKIS_GCC)  // gcc

#    define ARRAKIS_DIAGNOSTIC_PUSH() _Pragma("GCC diagnostic push")
#    define ARRAKIS_DIAGNOSTIC_POP() _Pragma("GCC diagnostic pop")

#    define ARRAKIS_DIAGNOSTIC_IGNORED_MSVC(id)
#    define ARRAKIS_DIAGNOSTIC_IGNORED_GCC(id) _Pragma(ARRAKIS_STR(GCC diagnostic ignored id))
#    if __GNUC__ >= 7L
#        define ARRAKIS_DIAGNOSTIC_IGNORED_GCC_SINCE7(id) ARRAKIS_DIAGNOSTIC_IGNORED_GCC(id)
#    else
#        define ARRAKIS_DIAGNOSTIC_IGNORED_GCC_SINCE7(id)
#    endif
#    define ARRAKIS_DIAGNOSTIC_IGNORED_CLANG(id)

#    define ARRAKIS_DIAGNOSTIC_IGNORED(id) ARRAKIS_DIAGNOSTIC_IGNORED_GCC(id)

#    define ARRAKIS_WARNING_OLD_STYLE_CAST
#    define ARRAKIS_WARNING_SIGN_CONVERSION
#    define ARRAKIS_WARNING_IMPLICIT_FALLTHROUGH "-Wimplicit-fallthrough"
#    define ARRAKIS_WARNING_CAST_ALING
#    define ARRAKIS_WARNING_UNUSED_FUNCTION

#elif defined(ARRAKIS_CLANG)  // clang

// https://stackoverflow.com/questions/13826722/how-do-i-define-a-macro-with-multiple-pragmas-for-clang
#    define ARRAKIS_DIAGNOSTIC_PUSH() _Pragma("clang diagnostic push")
#    define ARRAKIS_DIAGNOSTIC_POP() _Pragma("clang diagnostic pop")

#    define ARRAKIS_DIAGNOSTIC_IGNORED_MSVC(id)
#    define ARRAKIS_DIAGNOSTIC_IGNORED_GCC(id)
#    define ARRAKIS_DIAGNOSTIC_IGNORED_GCC_SINCE7(id)
#    define ARRAKIS_DIAGNOSTIC_IGNORED_CLANG(id) ARRAKIS_PRAGMA(clang diagnostic ignored id)

#    define ARRAKIS_DIAGNOSTIC_IGNORED(id) ARRAKIS_DIAGNOSTIC_IGNORED_CLANG(id)

#    define ARRAKIS_WARNING_OLD_STYLE_CAST "-Wold-style-cast"
#    define ARRAKIS_WARNING_SIGN_CONVERSION "-Wsign-conversion"
#    define ARRAKIS_WARNING_IMPLICIT_FALLTHROUGH "-Wimplicit-fallthrough"
#    define ARRAKIS_WARNING_CAST_ALING "-Wcast-align"
#    define ARRAKIS_WARNING_UNUSED_FUNCTION "-Wunused-function"

#elif defined(ARRAKIS_MSVC)  // msvc

// https://msdn.microsoft.com/en-us/library/d9x1s805.aspx
#    define ARRAKIS_DIAGNOSTIC_PUSH() __pragma(warning(push))
#    define ARRAKIS_DIAGNOSTIC_POP() __pragma(warning(pop))

#    define ARRAKIS_DIAGNOSTIC_IGNORED_MSVC(id) __pragma(warning(disable : id))
#    define ARRAKIS_DIAGNOSTIC_IGNORED_GCC(id)
#    define ARRAKIS_DIAGNOSTIC_IGNORED_GCC_SINCE7(id)
#    define ARRAKIS_DIAGNOSTIC_IGNORED_CLANG(id)

#    define ARRAKIS_DIAGNOSTIC_IGNORED(id) ARRAKIS_DIAGNOSTIC_IGNORED_MSVC(id)

#    define ARRAKIS_WARNING_OLD_STYLE_CAST
#    define ARRAKIS_WARNING_SIGN_CONVERSION
#    define ARRAKIS_WARNING_IMPLICIT_FALLTHROUGH
#    define ARRAKIS_WARNING_CAST_ALING
#    define ARRAKIS_WARNING_UNUSED_FUNCTION

#else

#    error "Unsupported compiler"

#endif
