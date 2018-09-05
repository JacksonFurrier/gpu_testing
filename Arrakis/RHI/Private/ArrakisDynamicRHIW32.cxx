#include <iostream>

#include "Common/windows_h_wrapper.h"
#include "RHI/Public/ArrakisDynamicRHI.h"

ArrakisDynamicRHI* PlatformCreateDynamicRHI() {
    ArrakisDynamicRHI* vDynamicRHI = nullptr;
    HMODULE vModule = ::LoadLibraryW(L"ArrakisRHIVulkand.dll");

    if (vModule == nullptr) {
        std::cerr << " Module loading not working :( " << std::endl;
        return nullptr;
    }

    auto* vCreateRHI = reinterpret_cast<ArrakisDynamicRHI* (*)()>(
      GetProcAddress(vModule, "?CreateRHI@@YAPEAVArrakisDynamicRHI@@XZ"));
    if (vCreateRHI == nullptr) {
        std::cerr << " Process address not working :( " << std::endl;
        return nullptr;
    }

    vDynamicRHI = vCreateRHI();

    return vDynamicRHI;
}