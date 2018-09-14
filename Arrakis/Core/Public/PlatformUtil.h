#pragma once

#include <stdint.h>

#ifdef ARRAKIS_WINDOWS
#    include "Common/windows_h_wrapper.h"
#endif

static uint64_t GetPageSize() {
#ifdef ARRAKIS_WINDOWS
    SYSTEM_INFO vSysInfo{};

    GetSystemInfo(&vSysInfo);

    return static_cast<uint64_t>(vSysInfo.dwPageSize);
#else
    throw "Unsupported platform";
#endif
}