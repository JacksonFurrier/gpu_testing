#include "RHIVulkan/Private/ArrakisDeviceVulkan.h"
#include "RHIVulkan/Private/ArrakisRHIVulkanPrivate.h"
#include "RHIVulkan/Public/ArrakisConfigurationVulkan.h"
#include "RHIVulkan/Public/ArrakisDynamicRHIVulkan.h"

#include <cassert>
#include <cstring>
#include <vector>

#if VULKAN_HAS_DEBUGGING_ENABLED

#    if VULKAN_ENABLE_DRAW_MARKERS
#        define RENDERDOC_LAYER_NAME "VK_LAYER_RENDERDOC_Capture"
#    endif

// List of validation layers which we want to activate for the instance

static const char* gRequiredLayersInstance[] = {"VK_LAYER_LUNARG_core_validation"};

#    define VULKAN_ENABLE_STANDARD_VALIDATION 1

// List of validation layers which we want to activate for the instance
static const char* gValidationLayersInstance[] = {
#    if VULKAN_ENABLE_API_DUMP
  "VK_LAYER_LUNARG_api_dump",
#    endif

#    if VULKAN_ENABLE_STANDARD_VALIDATION
  "VK_LAYER_LUNARG_standard_validation",
#    else
  "VK_LAYER_GOOGLE_threading",       "VK_LAYER_LUNARG_parameter_validation",
  "VK_LAYER_LUNARG_object_tracker",  "VK_LAYER_LUNARG_image",
  "VK_LAYER_LUNARG_core_validation", "VK_LAYER_LUNARG_api_dump",
  "VK_LAYER_GOOGLE_unique_objects",
#    endif
  "VK_LAYER_LUNARG_screenshot",
  //"VK_LAYER_LUNARG_vktrace",        TODO: this layer did not work, please check
};

// List of validation layers which we want to activate for the device
static const char* gRequiredLayersDevice[] = {
  "VK_LAYER_LUNARG_api_dump",
};

// List of validation layers which we want to activate for the device
static const char* gValidationLayersDevice[] = {
#    if VULKAN_ENABLE_API_DUMP
  "VK_LAYER_LUNARG_api_dump",
#    endif

#    if VULKAN_ENABLE_STANDARD_VALIDATION
  "VK_LAYER_LUNARG_standard_validation",
#    else
  "VK_LAYER_GOOGLE_threading",      "VK_LAYER_LUNARG_parameter_validation",
  "VK_LAYER_LUNARG_object_tracker", "VK_LAYER_LUNARG_core_validation",
  "VK_LAYER_GOOGLE_unique_objects",
#    endif
#    if VK_HEADER_VERSION >= 24
  "VK_LAYER_LUNARG_core_validation",
#    endif
  "VK_LAYER_LUNARG_screenshot", "VK_LAYER_LUNARG_vktrace"};
#endif

// Instance Extensions to enable
static const char* gInstanceExtensions[] = {VK_KHR_SURFACE_EXTENSION_NAME,
#if _WIN32
                                            VK_KHR_WIN32_SURFACE_EXTENSION_NAME,
#endif
#if !VULKAN_DISABLE_DEBUG_CALLBACK
                                            VK_EXT_DEBUG_REPORT_EXTENSION_NAME
#endif
};

// Device Extensions to enable
static const char* gDeviceExtensions[] = {
#if _WIN32
  VK_KHR_WIN32_SURFACE_EXTENSION_NAME,  // Lets see if it works at all! -- it does not. :(
#endif
  VK_KHR_SWAPCHAIN_EXTENSION_NAME,
};

struct ArrakisLayerExtension
{
    VkLayerProperties mLayerProps;
    std::vector<VkExtensionProperties> mExtensionProps;
};

static inline void GetInstanceLayerExtensions(
  std::string aLayerName,
  ArrakisLayerExtension& aLayerExtension)  // TODO: template metaprogram functions like this
{
    VkResult vResult;
    do {
        uint32_t vCount = 0;
        vResult = vkEnumerateInstanceExtensionProperties(nullptr, &vCount, nullptr);
        assert(vResult >= VK_SUCCESS);  //dodgy

        if (vCount > 0) {
            aLayerExtension.mExtensionProps.resize(vCount);
            vResult = vkEnumerateInstanceExtensionProperties(
              aLayerName.c_str(), &vCount, aLayerExtension.mExtensionProps.data());
            assert(vResult >= VK_SUCCESS);
        }
    } while (vResult == VK_INCOMPLETE);
}

static inline void GetDeviceLayerExtensions(VkPhysicalDevice aDevice, std::string aLayerName,
                                            ArrakisLayerExtension& aLayerExtension) {
    VkResult vResult;
    do {
        uint32_t vCount = 0;
        vResult = vkEnumerateDeviceExtensionProperties(aDevice, nullptr, &vCount, nullptr);
        assert(vResult >= VK_SUCCESS);  //dodgy again

        if (vCount > 0) {
            aLayerExtension.mExtensionProps.resize(vCount);
            vResult = vkEnumerateDeviceExtensionProperties(aDevice, aLayerName.c_str(), &vCount,
                                                           aLayerExtension.mExtensionProps.data());
            assert(vResult >= VK_SUCCESS);
        }
    } while (vResult == VK_INCOMPLETE);
}

void ArrakisDynamicRHIVulkan::GetInstanceLayersAndExtensions(
  std::vector<const char*>& aInstanceExtensions, std::vector<const char*>& aInstanceLayers) {
    VkResult vResult;
    ArrakisLayerExtension vGlobalExtensions;
    std::vector<ArrakisLayerExtension> vGlobalLayers;

    std::string vName;
    GetInstanceLayerExtensions(vName, vGlobalExtensions);

    std::vector<VkLayerProperties> vGlobalLayerProperties;

    uint32_t vInstanceLayerCount = 0;
    vResult = vkEnumerateInstanceLayerProperties(&vInstanceLayerCount, nullptr);
    assert(vResult >= VK_SUCCESS);

    vGlobalLayerProperties.resize(vInstanceLayerCount);
    vGlobalLayers.resize(vInstanceLayerCount);

    if (vInstanceLayerCount > 0) {
        do {
            // Hope that all are empty by default
            vResult =
              vkEnumerateInstanceLayerProperties(&vInstanceLayerCount, &vGlobalLayerProperties[0]);
            assert(vResult >= VK_SUCCESS);
        } while (vResult == VK_INCOMPLETE);
    }

    for (uint32_t i = 0; i < vGlobalLayerProperties.size(); ++i) {
        ArrakisLayerExtension* vLayer = new ArrakisLayerExtension;
        vLayer->mLayerProps = vGlobalLayerProperties[i];
        GetInstanceLayerExtensions(vGlobalLayerProperties[i].layerName, *vLayer);
    }

#ifdef VULKAN_HAS_DEBUGGING_ENABLED

    for (const auto& vInstanceName : gValidationLayersInstance /*gRequiredLayersInstance*/) {
        for (uint32_t i = 0; i < vGlobalLayers.size(); ++i) {
            if (std::strcmp(vInstanceName, vGlobalLayerProperties[i].layerName) == 0) {
                aInstanceLayers.push_back(vInstanceName);
                break;
            }
        }
    }

#endif

    for (uint32_t i = 0; i < vGlobalExtensions.mExtensionProps.size(); i++) {
        for (const auto& vInstanceExtension : gInstanceExtensions) {
            if (std::strcmp(vInstanceExtension, vGlobalExtensions.mExtensionProps[i].extensionName)
                == 0) {
                aInstanceExtensions.push_back(vInstanceExtension);
                break;
            }
        }
    }
}

void ArrakisDeviceVulkan::GetDeviceExtensions(std::vector<const char*>& aDeviceExtensions,
                                              std::vector<const char*>& aDeviceLayers,
                                              bool& aDebugMarkers) {
    std::vector<VkLayerProperties> vLayerProps;
    {
        uint32_t vPropCount = 0;
        vkEnumerateDeviceLayerProperties(mPhysDevice, &vPropCount, nullptr);
        vLayerProps.resize(vPropCount);
        vkEnumerateDeviceLayerProperties(mPhysDevice, &vPropCount, vLayerProps.data());
    }

#if VULKAN_HAS_DEBUGGING_ENABLED
    bool vRenderDocFound = false;

#    if VULKAN_HAS_DRAW_MARKERS_ENABLED
    bool vDebugMarkerFound = false;
    for (uint32_t i = 0; i < vLayerProps.size(); ++i)  //TEST ME!
    {
        if (std::strcmp(vLayerProps[i].layerName, RENDERDOC_LAYER_NAME)) {
            vRenderDocFound = true;
        }

        if (std::strcmp(vLayerProps[i].layerName, VK_EXT_DEBUG_MARKER_EXTENSION_NAME)) {
            vDebugMarkerFound = true;
        }
    }
#    endif

    for (const auto& vDeviceLayer : gValidationLayersDevice) {
        for (uint32_t i = 0; i < vLayerProps.size(); ++i) {
            if (std::strcmp(vDeviceLayer, vLayerProps[i].layerName) == 0) {
                aDeviceLayers.push_back(vDeviceLayer);
                break;
            }
        }
    }
#endif

    ArrakisLayerExtension vExtensions;

    std::string vString;
    GetDeviceLayerExtensions(mPhysDevice, vString, vExtensions);

    for (const auto& vDeviceExtension : gDeviceExtensions) {
        for (uint32_t i = 0; i < vExtensions.mExtensionProps.size(); ++i) {
            if (std::strcmp(vDeviceExtension, vExtensions.mExtensionProps[i].extensionName) == 0) {
                aDeviceExtensions.push_back(vDeviceExtension);
                break;
            }
        }
    }

#if VULKAN_HAS_DRAW_MARKERS_ENABLED
    {
        if (vRenderDocFound) {
            for (uint32_t i = 0; i < vExtensions.mExtensionProps.size(); ++i) {
                if (!std::strcmp(vExtensions.mExtensionProps[i].extensionName,
                                 VK_EXT_DEBUG_MARKER_EXTENSION_NAME)) {
                    aDeviceExtensions.push_back(VK_EXT_DEBUG_MARKER_EXTENSION_NAME);
                    aDebugMarkers = true;
                    break;
                }
            }
        }
    }
#endif
}