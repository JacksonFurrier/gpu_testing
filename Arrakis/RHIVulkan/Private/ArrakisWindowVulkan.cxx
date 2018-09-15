#include "RHIVulkan/Public/ArrakisWindowVulkan.h"

#include <cstdio>
#include <iostream>
#include <string>

#include "SDL.h"
#include "SDL_vulkan.h"

ArrakisWindowVulkan::ArrakisWindowVulkan(const char* aName, uint32_t aWidth, uint32_t aHeight)
  : ArrakisWindow(aName, aWidth, aHeight) {
    InitWindow(aName, aWidth, aHeight);
    uint32_t vExtensionCount;
    SDL_Vulkan_GetInstanceExtensions(mWindowHandle, &vExtensionCount, nullptr);
    mExtensions.resize(vExtensionCount);
    SDL_Vulkan_GetInstanceExtensions(mWindowHandle, &vExtensionCount, mExtensions.data());
}

ArrakisWindowVulkan::~ArrakisWindowVulkan() {
    if (mSurface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(mInstance, mSurface, nullptr);
    }
    SDL_DestroyWindow(mWindowHandle);
    SDL_Quit();
}

void ArrakisWindowVulkan::CreateSurface(VkInstance aInstance) {
    mInstance = aInstance;
    SDL_Vulkan_CreateSurface(mWindowHandle, aInstance, &mSurface);
}

void ArrakisWindowVulkan::InitWindow(const char* aName, uint32_t aWidth,
                                     uint32_t aHeight)  //propagate error up laters
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return;
    }

    mWindowHandle =
      SDL_CreateWindow(aName, 0, 0, aWidth, aHeight, SDL_WINDOW_SHOWN | SDL_WINDOW_VULKAN);
    if (mWindowHandle == nullptr) {
        std::cerr << "Initialization of window handler not working" << std::endl;
        SDL_Quit();
        return;
    }
}

const char* const* ArrakisWindowVulkan::GetRequiredExtensions() const {
    return mExtensions.data();
}
uint32_t ArrakisWindowVulkan::GetRequiredExtensionCount() const {
    return mExtensions.size();
}

bool ArrakisWindowVulkan::HandleEvents() {
    SDL_Event e;
    while (SDL_PollEvent(&e) != 0) {
        if (e.type == SDL_QUIT) {
            return true;
        }
        else if (e.type == SDL_KEYDOWN) {
            if (e.key.keysym.sym == SDLK_PRINTSCREEN) {
                //TODO this does not work, probably because of the vulkan surface
                std::string vFilename = "screenshot.bmp";
                SDL_vulkanSurface* vVulkanSurface = &mSurface;
                SDL_Surface* vSurface = SDL_GetWindowSurface(mWindowHandle);
                if (int retcode = SDL_SaveBMP(vSurface, vFilename.c_str()); retcode == 0) {
                    std::puts(("Screenshot has been taken to: '" + vFilename + "'\n").c_str());
                }
                else {
                    std::puts(
                      ("Failed to take screenshot, error code: " + std::to_string(retcode) + "\n")
                        .c_str());
                }
            }
        }
    }
    return false;
}
