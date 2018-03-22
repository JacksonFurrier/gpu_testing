#include "ArrakisShellW32.h"
#include "ArrakisRHI.h"
#include "Windows/LibraryUtilitiesWindows.h"

ArrakisShellW32::ArrakisShellW32(const std::string aApplicationName)    
{
    InitRenderingEnvironment();
}

void ArrakisShellW32::AddGameTime(float aTime)
{
   //mRenderVulkan->Simulate();
}

void ArrakisShellW32::InitRenderingEnvironment()
{
    //startup Renderer and RHI, mwam    
    auto vArrakisRHIInit = Windows::LoadFunction<void (*)()>("ArrakisRHId.dll", "?ArrakisRHIInit@@YAXXZ");
    vArrakisRHIInit();
}

void ArrakisShellW32::Run()
{
    //Kick off rendering, computation, AI, UI
}

void ArrakisShellW32::Quit()
{    
    //stop subsystems
    //rendering, computation, AI, HUD/HID
}

ArrakisShellW32::~ArrakisShellW32()
{
    //do smt in the end
}
