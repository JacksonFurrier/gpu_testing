#include <windows.h>
#include <iostream>
#include <cassert>
#include <string>
#include <string_view>

namespace Windows
{
    template< typename TFunc >
    TFunc LoadFunction(std::string aLibraryName, std::string aFunctionName)
    {    
        HMODULE vLib = ::LoadLibrary(aLibraryName.c_str());
        if(!vLib) {
            std::cout << " Can't load library "<< aLibraryName << std::endl;
            assert(false);
        }
        
        TFunc vFunction = reinterpret_cast<TFunc>(::GetProcAddress(vLib, aFunctionName.c_str()));
        if(!vFunction) {
            //std::cout << " Can't load function " + aFunctionName + " from library: " + aLibraryName << std::endl;
            assert(false);
        }
    
        return vFunction;
    }
};