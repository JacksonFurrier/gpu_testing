#pragma once

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>
#ifdef _WIN32
#    include <fcntl.h>
#    include <io.h>
#    include <windows.h>
#endif

#include <iostream>
#include "RHIVulkan/Private/ArrakisRHIVulkanPrivate.h"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

namespace vkdebug
{
VKAPI_ATTR VkBool32 VKAPI_CALL MyDebugReportCallback(VkDebugReportFlagsEXT flags,
                                                     VkDebugReportObjectTypeEXT objectType,
                                                     uint64_t object, size_t location,
                                                     int32_t messageCode, const char* pLayerPrefix,
                                                     const char* pMessage, void* pUserData);

void vkSetupDebugging(VkInstance aInstance, VkDebugReportFlagsEXT aFlags,
                      VkDebugReportCallbackEXT aReportCallback);

};  // namespace vkdebug