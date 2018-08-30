// ArrakisRenderer.cpp : Defines the entry point for the console application.
//
#include "ArrakisShellW32.h"

int main() {
    {
        std::string vAppName = "Arrakis";
        ArrakisShellW32::tPtr vArrakisShell =
          std::make_shared<ArrakisShellW32>(std::move(vAppName));
        vArrakisShell->Run();
        vArrakisShell->Quit();
    }

    return 0;
}