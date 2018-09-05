#include "Engine/Public/ArrakisShellW32.h"

#include <iostream>

#include "Core/Public/Windows/LibraryUtilitiesWindows.h"
#include "RHI/Public/ArrakisRHI.h"
#include "RHI/Public/ArrakisRHIContext.h"
#include "RHI/Public/ArrakisWindow.h"
#include "RHIVulkan/Public/ArrakisDynamicRHIVulkan.h"
#include "Renderer/Public/ArrakisModuleResource.h"
#include "Renderer/Public/ArrakisRenderer.h"

ArrakisShellW32::ArrakisShellW32(const std::string aApplicationName) {
    InitRenderingEnvironment();
}

void ArrakisShellW32::AddGameTime(float aTime) {
}

void ArrakisShellW32::InitRenderingEnvironment() {
    mRhi.reset(new ArrakisDynamicRHIVulkan);

    mWindow.reset(mRhi->RHICreateWindow(1920, 1080, "Arrakis", nullptr));

    mRhi->RHIInit(mWindow.get());  //TODO smart pointer

    mContext.reset(mRhi->RHISetContext(mWindow.get()));

    mRenderer.reset(new ArrakisRenderer(mRhi.get(), mContext.get()));

    mRenderer->StartJobs();
}

void ArrakisShellW32::Run() {
    while (!mWindow->HandleEvents()) {
        //std::cout << "main thread running..." << std::endl;
    }
}

void ArrakisShellW32::Quit() {
    mRenderer->QuitJobs();
    mQuitFunction();
    //stop subsystems
    //rendering, computation, AI, HUD/HID
}

ArrakisShellW32::~ArrakisShellW32() {
    //do smt in the end
}
