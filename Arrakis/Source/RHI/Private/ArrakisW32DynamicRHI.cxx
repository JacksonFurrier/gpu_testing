#include "ArrakisDynamicRHI.h"
#include <iostream>
#include <windows.h>

ArrakisDynamicRHI* PlatformCreateDynamicRHI()
{
    ArrakisDynamicRHI* vDynamicRHI = nullptr;
    HMODULE vModule = ::LoadLibraryW(L"ArrakisRHIVulkand.dll");

    if(vModule == nullptr)
    {
        std::cerr<< " Module loading not working :( "<< std::endl;
        return nullptr;
    }
        
    vDynamicRHI = reinterpret_cast<ArrakisDynamicRHI*>( GetProcAddress(vModule, "CreateRHI") );
    if(vDynamicRHI == nullptr)
    {
        std::cerr<<" Process address not working :( "<<std::endl;
        return nullptr;
    }

    return nullptr;
}