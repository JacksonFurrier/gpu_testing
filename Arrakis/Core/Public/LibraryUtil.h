#pragma once

#include <cassert>
#include <iostream>
#include <string>

#if defined(ARRAKIS_WINDOWS)
#    include "Common/windows_h_wrapper.h"
#endif

namespace Windows
{
template <typename TFunc>
TFunc LoadFunction(std::string aLibraryName, std::string aFunctionName) {
#if defined(ARRAKIS_WINDOWS)
    HMODULE vLib = ::LoadLibraryA(aLibraryName.c_str());
    if (!vLib) {
        std::cout << "Can't load library " << aLibraryName << ". GetLastError:" << GetLastError()
                  << std::endl;
        assert(false);
    }

    TFunc vFunction = reinterpret_cast<TFunc>(::GetProcAddress(vLib, aFunctionName.c_str()));
    if (!vFunction) {
        //std::cout << " Can't load function " + aFunctionName + " from library: " + aLibraryName << std::endl;
        assert(false);
    }

    return vFunction;
#else
    throw "Unsupported platform";
#endif
}
};  // namespace Windows