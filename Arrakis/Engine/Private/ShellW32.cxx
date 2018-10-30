#include "Engine/Public/ShellW32.h"

#include <iostream>

#include "RHI/Public/RHI.h"
#include "RHI/Public/RHIContext.h"
#include "RHI/Public/Window.h"
#include "RHIVulkan/Public/DynamicRHIVulkan.h"
#include "Renderer/Public/ModuleResource.h"
#include "Renderer/Public/Renderer.h"

ShellW32::ShellW32(const std::string aApplicationName) {
    InitRenderingEnvironment();
}

void ShellW32::AddGameTime(float aTime) {
}

void ShellW32::InitRenderingEnvironment() {
    mSharedData = std::make_shared<TmpSharedData>();
    mRhi = makeUnique<DynamicRHIVulkan>();

    mWindow = mRhi->RHICreateWindow(1920, 1080, "", nullptr);

    mRhi->RHIInit(mWindow.get());

    mContext = mRhi->RHISetContext(mWindow.get());

    mRenderer = makeUnique<Renderer>(mRhi.get(), mContext.get(), mSharedData);

    mRenderer->StartJobs();
}

void ShellW32::Run() {
    while (!mWindow->HandleEvents(mSharedData)) {
        //std::cout << "main thread running..." << std::endl;
    }
}

void ShellW32::Quit() {
    mRenderer->QuitJobs();
    //stop subsystems
    //rendering, computation, AI, HUD/HID
}

ShellW32::~ShellW32() {
    //do smt in the end
}
