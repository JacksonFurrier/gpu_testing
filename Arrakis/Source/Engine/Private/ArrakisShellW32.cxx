#include "ArrakisShellW32.h"
#include "ArrakisRHI.h"
#include "ArrakisRHIContext.h"
#include "Windows/LibraryUtilitiesWindows.h"
#include "ArrakisRenderer.h"

ArrakisShellW32::ArrakisShellW32(const std::string aApplicationName)    
{
    InitRenderingEnvironment();
}

void ArrakisShellW32::AddGameTime(float aTime)
{   
}

void ArrakisShellW32::InitRenderingEnvironment()
{
    //startup Renderer and RHI, ugly but still prototype
    auto vArrakisRHIInit = Windows::LoadFunction<void (*)()>("ArrakisRHId.dll", "?ArrakisRHIInit@@YAXXZ");
    vArrakisRHIInit();

    //get function to create a window
    auto vArrakisCreateWindow = Windows::LoadFunction<ArrakisWindow* (*)(uint32_t, uint32_t, const char*, ArrakisWindow*)>("ArrakisRHId.dll",
                                                                                                                           "?ContextCreateWindow@@YAPEAVArrakisWindow@@IIPEBDPEAX@Z");
    auto* vWindow = vArrakisCreateWindow(1920, 1080, "Arrakis", nullptr); //get here info about max resolution on current platform

    //get function to create a context
    auto vArrakisMakeContext = Windows::LoadFunction<void (*)(ArrakisWindow*)>("ArrakisRHId.dll", "?MakeContext@@YAXPEAVArrakisWindow@@@Z");
    vArrakisMakeContext(vWindow); //create context with current window

    //Load and Start render jobs!
    auto vArrakisStartRenderJobs = Windows::LoadFunction<void (*)()>("ArrakisRendererd.dll", "?StartRenderJobs@@YAXXZ");
    vArrakisStartRenderJobs();
}

void ArrakisShellW32::Run()
{
    while(true)
    {
        //MSG passing here

        break; //just for testing
    }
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
