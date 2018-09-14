// ArrakisRenderer.cpp : Defines the entry point for the console application.
//
#include "Engine/Public/ArrakisShellW32.h"

#include <string>

int main() {
    {
        std::string vAppName = "Arrakis";
        std::shared_ptr<ArrakisShell> vArrakisShell =
          std::make_shared<ArrakisShellW32>(std::move(vAppName));
        vArrakisShell->Run();
        vArrakisShell->Quit();
    }

    return 0;
}