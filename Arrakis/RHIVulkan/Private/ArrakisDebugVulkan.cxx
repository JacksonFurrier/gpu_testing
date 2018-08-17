#include "RHIVulkan/Public/ArrakisDebugVulkan.h"

#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif

namespace vkdebug
{
VkDebugReportCallbackEXT MessageCallback;

VKAPI_ATTR VkBool32 VKAPI_CALL MyDebugReportCallback(VkDebugReportFlagsEXT flags,
                                                     VkDebugReportObjectTypeEXT objectType,
                                                     uint64_t object, size_t location,
                                                     int32_t messageCode, const char* pLayerPrefix,
                                                     const char* pMessage, void* pUserData) {
    std::cerr << pMessage << std::endl;
    return VK_FALSE;
}

PFN_vkCreateDebugReportCallbackEXT vkCreateDebugReportCallbackEXT = VK_NULL_HANDLE;
PFN_vkDestroyDebugReportCallbackEXT vkDestroyDebugReportCallbackEXT = VK_NULL_HANDLE;
PFN_vkDebugReportMessageEXT vkDebugBreakCallbackEXT = VK_NULL_HANDLE;

void vkSetupDebugging(VkInstance aInstance, VkDebugReportFlagsEXT aFlags,
                      VkDebugReportCallbackEXT aReportCallback) {
    VkResult U_ASSERT_ONLY vResult;

    vkCreateDebugReportCallbackEXT = reinterpret_cast<PFN_vkCreateDebugReportCallbackEXT>(
      vkGetInstanceProcAddr(aInstance, "vkCreateDebugReportCallbackEXT"));
    vkDestroyDebugReportCallbackEXT = reinterpret_cast<PFN_vkDestroyDebugReportCallbackEXT>(
      vkGetInstanceProcAddr(aInstance, "vkDestroyDebugReportCallbackEXT"));
    vkDebugBreakCallbackEXT = reinterpret_cast<PFN_vkDebugReportMessageEXT>(
      vkGetInstanceProcAddr(aInstance, "vkDebugReportMessageEXT"));

    VkDebugReportCallbackCreateInfoEXT vDebugCreateInfo = {};
    vDebugCreateInfo.sType = VK_STRUCTURE_TYPE_DEBUG_REPORT_CREATE_INFO_EXT;
    vDebugCreateInfo.pfnCallback = reinterpret_cast<PFN_vkDebugReportCallbackEXT>(
      MyDebugReportCallback);  //hope it works, magic, magic, magic
    vDebugCreateInfo.flags = aFlags;

    assert(vkCreateDebugReportCallbackEXT != nullptr);
    vResult = vkCreateDebugReportCallbackEXT(
      aInstance, &vDebugCreateInfo, nullptr,
      (aReportCallback != VK_NULL_HANDLE) ? &aReportCallback : &MessageCallback);
    assert(vResult == VK_SUCCESS);
}
};  // namespace vkdebug
