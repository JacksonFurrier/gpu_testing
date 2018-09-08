#pragma once

#include <stdint.h>

#define WIN32_LEAN_AND_MEAN
#include "Common/windows_h_wrapper.h"

static uint64_t GetPageSize() {
    SYSTEM_INFO vSysInfo{};

    GetSystemInfo(&vSysInfo);

    return static_cast<uint64_t>(vSysInfo.dwPageSize);
}