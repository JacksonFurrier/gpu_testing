add_library(ArrakisRHIVulkan SHARED 
    Private/ArrakisBufferVulkan.cxx
    Private/ArrakisDebugVulkan.cxx
    Private/ArrakisDescriptorPoolVulkan.cxx
    Private/ArrakisDescriptorSetLayoutVulkan.cxx
    Private/ArrakisDescriptorSetVulkan.cxx
    Private/ArrakisDescriptorWriteVulkan.cxx
    Private/ArrakisDeviceVulkan.cxx
    Private/ArrakisDeviceVulkan.h
    Private/ArrakisDynamicRHIVulkan.cxx
    Private/ArrakisLayersVulkan.cxx
    Private/ArrakisLoaderVulkan.cxx
    Private/ArrakisLoaderVulkan.h
    Private/ArrakisMemoryVulkan.cxx
    Private/ArrakisPipelineLayoutVulkan.cxx
    Private/ArrakisPipelineVulkan.cxx
    Private/ArrakisRenderContextVulkan.cxx
    Private/ArrakisRenderPassVulkan.cxx
    Private/ArrakisRenderPassVulkan.h
    Private/ArrakisRHIContextVulkan.cxx
    Private/ArrakisRHIVulkan.cxx
    Private/ArrakisRHIVulkanPrivate.h
    Private/ArrakisShaderStageInfoVulkan.cxx
    Private/ArrakisWindowVulkan.cxx
    Public/ArrakisBufferVulkan.h
    Public/ArrakisConfigurationVulkan.h
    Public/ArrakisDebugVulkan.h
    Public/ArrakisDescriptorPoolVulkan.h
    Public/ArrakisDescriptorSetLayoutVulkan.h
    Public/ArrakisDescriptorSetVulkan.h
    Public/ArrakisDescriptorWriteVulkan.h
    Public/ArrakisDynamicRHIVulkan.h
    Public/ArrakisMemoryVulkan.h
    Public/ArrakisPipelineLayoutVulkan.h
    Public/ArrakisPipelineVulkan.h
    Public/ArrakisRenderContextVulkan.h
    Public/ArrakisRHIContextVulkan.h
    Public/ArrakisRHIVulkan.h
    Public/ArrakisShaderStageInfoVulkan.h
    Public/ArrakisWindowVulkan.h
    )

target_link_libraries(ArrakisRHIVulkan PUBLIC
    ArrakisConfig
    ArrakisRHI
    ThirdParty-glm
    ThirdParty-vulkan
    )

include(GenerateExportHeader)
generate_export_header(ArrakisRHIVulkan)
target_compile_definitions(ArrakisRHI PRIVATE ArrakisRHIVulkan_EXPORTS)
