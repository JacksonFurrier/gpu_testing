#include "ArrakisWindowVulkan.h"

#include <iostream>

//#if defined(ARRAKIS_SDL2)
#include "SDL.h"
#include "SDL_vulkan.h"
//#else
//    #error "Window Handling API is not present!"
//#endif

ArrakisWindowVulkan::ArrakisWindowVulkan(const char* aName, uint32_t aWidth, uint32_t aHeight)
  : ArrakisWindow(aName, aWidth, aHeight) {
    InitWindow(aName, aWidth, aHeight);
    uint32_t vExtensionCount;
    SDL_Vulkan_GetInstanceExtensions(static_cast<SDL_Window*>(mWindowHandle), &vExtensionCount,
                                     nullptr);
    mExtensions.resize(vExtensionCount);
    SDL_Vulkan_GetInstanceExtensions(static_cast<SDL_Window*>(mWindowHandle), &vExtensionCount,
                                     mExtensions.data());
}

ArrakisWindowVulkan::~ArrakisWindowVulkan() {
    if (mSurface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(mInstance, mSurface, nullptr);
    }
    SDL_DestroyWindow(static_cast<SDL_Window*>(mWindowHandle));
    SDL_Quit();
}

void ArrakisWindowVulkan::CreateSurface(VkInstance aInstance) {
    mInstance = aInstance;
    SDL_Vulkan_CreateSurface(static_cast<SDL_Window*>(mWindowHandle), aInstance, &mSurface);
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
    }
    return false;
}
