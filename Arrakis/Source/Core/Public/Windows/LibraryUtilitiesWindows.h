#include <windows.h>
#include <iostream>

namespace Windows
{

    using __stdcall = tFuncPtr;

    static void LoadFunction(std::string aLibraryName, std::string aFunctionName)
    {    
        hinstance vLib = LoadLibrary(aLibraryName);
        if(!vLib) {
            std::cout << " Can't load library " << std::endl;
            assert(false);
        }

        tFuncPtr vFunction = static_cast<tFuncPtr>(GetProcAddress(hGetProcIDDLL, aFunctionName));
        if(!tFuncPtr) {
            std::cout << " Can't load function " + aFunctionName + " from library: " + aLibraryName << std::endl;
            assert(false);
        }
    }

    hinstance LoadLibrary(std::string aLibraryName)
    {
        return hGetProcIDDLL = ::LoadLibraryW("aLibraryName");
    }

};