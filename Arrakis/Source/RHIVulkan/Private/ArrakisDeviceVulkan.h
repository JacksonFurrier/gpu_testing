#pragma once
#include <vulkan/vulkan.h> //Erase later it is just a placeholder to get rid of IDE warnings

class ArrakisDeviceVulkan
{
    public:
    ArrakisDeviceVulkan();
    ~ArrakisDeviceVulkan();

    InitDevice();

    private:
    VkDevice mDevice;
    VkPhysicalDevice mDevice;
};