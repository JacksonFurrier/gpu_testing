// Renderer.cpp : Defines the entry point for the console application.
//
#include "Engine/Public/ShellW32.h"

#include <string>

int main() {
    {
        std::string vAppName = "";
        std::shared_ptr<Shell> vShell =
          std::make_shared<ShellW32>(std::move(vAppName));
        vShell->Run();
        vShell->Quit();
    }

    return 0;
}