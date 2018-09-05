#pragma once

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#ifdef ARRAKIS_WINDOWS
#    include <fcntl.h>
#    include <io.h>
#    include "Common/windows_h_wrapper.h"
#endif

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