// ArrakisRenderer.cpp : Defines the entry point for the console application.
//
#include "ArrakisShellW32.h"

int main()
{

    {
        std::string vAppName = "Arrakis Render";
        ArrakisShellW32::tPtr vArrakisShell = std::make_shared<ArrakisShellW32>(vAppName);
        vArrakisShell->Run();
    }
 
    return 0;
}

    