#pragma once

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#define VK_USE_PLATFORM_WIN32_KHR
#define NOMINMAX /* Don't let Windows define min() or max() */
#define APP_NAME_STR_LEN 80

#include <vulkan/vulkan.h> //use macro

struct ArrakisRenderConnection
{

    ArrakisRenderConnection()
        : mWindow(nullptr), mConnection(GetModuleHandle(nullptr))
    {
    }

    HWND mWindow;
    HINSTANCE mConnection;
};

#pragma comment(linker, "/subsystem:console")

#else // _WIN32
#define VK_USE_PLATFORM_XCB_KHR
#include <unistd.h>

//DIEyoung

#endif // _WIN32
