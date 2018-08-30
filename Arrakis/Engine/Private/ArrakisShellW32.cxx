#include "Engine/Public/ArrakisShellW32.h"

#include <iostream>

#include "Core/Public/Windows/LibraryUtilitiesWindows.h"
#include "RHI/Public/ArrakisRHI.h"
#include "RHI/Public/ArrakisRHIContext.h"
#include "RHI/Public/ArrakisWindow.h"
#include "Renderer/Public/ArrakisRenderer.h"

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
    mWindow = vArrakisCreateWindow(
      1920, 1080, "Arrakis", nullptr);  //get here info about max resolution on current platform

    //Create vulkan instance
    auto vArrakisRHICreateDevice = Windows::LoadFunction<void (*)(ArrakisWindow*)>(
      "ArrakisRHId.dll", "?ArrakisRHICreateDevice@@YAXPEAVArrakisWindow@@@Z");
    vArrakisRHICreateDevice(mWindow);

    //get function to create a context
    auto vArrakisMakeContext = Windows::LoadFunction<ArrakisRHIContext* (*)(ArrakisWindow*)>(
      "ArrakisRHId.dll", "?MakeContext@@YAPEAVArrakisRHIContext@@PEAVArrakisWindow@@@Z");
    mContext = vArrakisMakeContext(mWindow);  //create context with current window

    //Load and Start render jobs!
    auto vArrakisStartRenderJobs = Windows::LoadFunction<void (*)(ArrakisRHIContext*)>(
      "ArrakisRendererd.dll", "?StartRenderJobs@@YAXPEAVArrakisRHIContext@@@Z");
    vArrakisStartRenderJobs(mContext);

    //Load and Start render jobs!
    mQuitFunction =
      Windows::LoadFunction<void (*)()>("ArrakisRendererd.dll", "?QuitRenderJobs@@YAXXZ");
}

void ArrakisShellW32::Run() {
    while (!mWindow->HandleEvents()) {
        //std::cout << "main thread running..." << std::endl;
    }
}

void ArrakisShellW32::Quit() {
    mQuitFunction();
    //stop subsystems
    //rendering, computation, AI, HUD/HID
}

ArrakisShellW32::~ArrakisShellW32() {
    //do smt in the end
}
