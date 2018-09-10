#pragma once

#define ARRAKIS_NOT_COPYABLE(classname)   \
    classname(const classname&) = delete; \
    classname& operator=(const classname&) = delete

#ifdef ARRAKIS_WINDOWS
#    define ARRAKIS_FORCEINLINE __forceinline
#else
#    define ARRAKIS_FORCEINLINE
#endif

template <typename... Args>
void _ignoreVariables(const Args&...) noexcept {
}

#define ARRAKIS_UNUSED(...) _ignoreVariables(__VA_ARGS__)
