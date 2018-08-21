#include "ArrakisShellW32.h"
#include "ArrakisRHI.h"
#include "ArrakisRHIContext.h"
#include "ArrakisRenderer.h"
#include "Windows/LibraryUtilitiesWindows.h"

ArrakisShellW32::ArrakisShellW32(const std::string aApplicationName) {
    InitRenderingEnvironment();
}

void ArrakisShellW32::AddGameTime(float aTime) {
}

void ArrakisShellW32::InitRenderingEnvironment() {
    //startup Renderer and RHI, ugly but still prototype
    auto vArrakisRHIInit =
      Windows::LoadFunction<void (*)()>("ArrakisRHId.dll", "?ArrakisRHIInit@@YAXXZ");
    vArrakisRHIInit();

    //get function to create a window
    auto vArrakisCreateWindow =
      Windows::LoadFunction<ArrakisWindow* (*)(uint32_t, uint32_t, const char*, ArrakisWindow*)>(
        "ArrakisRHId.dll", "?ContextCreateWindow@@YAPEAVArrakisWindow@@IIPEBDPEAX@Z");
    auto* vWindow = vArrakisCreateWindow(
      1920, 1080, "Arrakis", nullptr);  //get here info about max resolution on current platform

    //get function to create a context
    //?MakeContext@@YAXPEAVArrakisWindow@@@Z
    auto vArrakisMakeContext = Windows::LoadFunction<ArrakisRHIContext* (*)(ArrakisWindow*)>(
      "ArrakisRHId.dll", "?MakeContext@@YAPEAVArrakisRHIContext@@PEAVArrakisWindow@@@Z");
    auto vContext = vArrakisMakeContext(vWindow);  //create context with current window

    //Load and Start render jobs!
    //?StartRenderJobs@@YAXXZ
    auto vArrakisStartRenderJobs = Windows::LoadFunction<void (*)(ArrakisRHIContext*)>(
      "ArrakisRendererd.dll", "?StartRenderJobs@@YAXPEAVArrakisRHIContext@@@Z");
    vArrakisStartRenderJobs(vContext);
}

void ArrakisShellW32::Run() {
    while (true) {
        //MSG passing here

        break;  //just for testing
    }
}

void ArrakisShellW32::Quit() {
    //stop subsystems
    //rendering, computation, AI, HUD/HID
}

ArrakisShellW32::~ArrakisShellW32() {
    //do smt in the end
}
