#include "RHIVulkan/Public/ArrakisWindowVulkan.h"

#include <cstdio>
#include <iostream>
#include <map>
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

bool ArrakisWindowVulkan::HandleEvents(std::shared_ptr<TmpSharedData> aData) {
    SDL_Event e;
    std::map<int, uint32_t*> mMouseKeyMap{{SDL_BUTTON_LEFT, &mButtonStates.mLeftMouseButton},
                                          {SDL_BUTTON_RIGHT, &mButtonStates.mRightMouseButton},
                                          {SDL_BUTTON_MIDDLE, &mButtonStates.mMiddleMouseButton}};
    std::map<int, uint32_t*> mKeyboardKeyMap{
      {SDLK_1, &mButtonStates.mButton_1},
      {SDLK_2, &mButtonStates.mButton_2},
      {SDLK_3, &mButtonStates.mButton_3},
      {SDLK_LSHIFT, &mButtonStates.mButton_lshift},
      {SDLK_LCTRL, &mButtonStates.mButton_lctrl},
      {SDLK_UP, &mButtonStates.mButton_uparrow},
      {SDLK_DOWN, &mButtonStates.mButton_downarrow},
      {SDLK_LEFT, &mButtonStates.mButton_leftarrow},
      {SDLK_RIGHT, &mButtonStates.mButton_rightarrow},
    };
    //mKeyMap[SDL_BUTTON_LEFT] = &mButtonStates.mLeftMouseButton;
    while (SDL_PollEvent(&e) != 0) {
        if (e.type == SDL_QUIT) {
            return true;
        }
        else if (e.type == SDL_KEYDOWN) {
            if (auto itr = mKeyboardKeyMap.find(e.key.keysym.sym); itr != mKeyboardKeyMap.end()) {
                *itr->second = 1;
            }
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
            else if (e.key.keysym.sym == SDLK_t) {
                aData->mEventQueue.PushEvent(SharedEventQueue::WindowEvent{
                  SharedEventQueue::Feature::TOGGLE_TRANSMITTANCE, mButtonStates});
            }
            else if (e.key.keysym.sym == SDLK_r) {
                aData->mEventQueue.PushEvent(SharedEventQueue::WindowEvent{
                  SharedEventQueue::Feature::TOGGLE_ROTATE, mButtonStates});
            }
            else if (e.key.keysym.sym == SDLK_d) {
                aData->mEventQueue.PushEvent(SharedEventQueue::WindowEvent{
                  SharedEventQueue::Feature::TOGGLE_TESTDATA, mButtonStates});
            }
            else if (e.key.keysym.sym == SDLK_q) {
                aData->mEventQueue.PushEvent(SharedEventQueue::WindowEvent{
                  SharedEventQueue::Feature::TOGGLE_QUALITY, mButtonStates});
            }
            else if (e.key.keysym.sym == SDLK_s) {
                aData->mEventQueue.PushEvent(SharedEventQueue::WindowEvent{
                  SharedEventQueue::Feature::TOGGLE_SEGMENTATION, mButtonStates});
            }
        }
        else if (e.type == SDL_KEYUP) {
            if (auto itr = mKeyboardKeyMap.find(e.key.keysym.sym); itr != mKeyboardKeyMap.end()) {
                *itr->second = 0;
            }
        }
        else if (e.type == SDL_MOUSEBUTTONDOWN) {
            if (auto itr = mMouseKeyMap.find(e.button.button); itr != mMouseKeyMap.end()) {
                *itr->second = 1;
            }
        }
        else if (e.type == SDL_MOUSEBUTTONUP) {
            if (auto itr = mMouseKeyMap.find(e.button.button); itr != mMouseKeyMap.end()) {
                *itr->second = 0;
            }
        }
        else if (e.type == SDL_MOUSEMOTION) {
            aData->mEventQueue.PushEvent(SharedEventQueue::WindowEvent{
              SharedEventQueue::MouseMovement{AML::vec2(e.motion.xrel, e.motion.yrel)},
              mButtonStates});
        }
        else if (e.type == SDL_MOUSEWHEEL) {
            aData->mEventQueue.PushEvent(SharedEventQueue::WindowEvent{
              SharedEventQueue::MouseWheel{static_cast<float>(e.wheel.y)}, mButtonStates});
        }
    }
    return false;
}
