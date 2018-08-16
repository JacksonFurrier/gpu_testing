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
    Private/ArrakisRHIVulkan.cxx
    Private/ArrakisRHiVulkanPrivate.h
    Private/ArrakisShaderStageInfoVulkan.cxx
    Private/ArrakisPipelineLayoutVulkan.cxx
    Private/ArrakisPipelineVulkan.cxx
    Private/ArrakisRenderContextVulkan.cxx
    Private/ArrakisRHIContextVulkan.cxx
    Private/ArrakisMemoryVulkan.cxx
)

include(GenerateExportHeader)
generate_export_header(ArrakisRHIVulkan)

add_dependencies(ArrakisRHIVulkan ArrakisRHI)

target_include_directories(ArrakisRHIVulkan
    PUBLIC  Public
            ${CMAKE_CURRENT_BINARY_DIR}
    PRIVATE ${PROJECT_SOURCE_DIR}/Arrakis/ThirdParty #TODO
)



set_target_properties(ArrakisRHIVulkan PROPERTIES
          DEFINE_SYMBOL "ArrakisRHIVulkan_EXPORTS"
)

find_library(ArrakisRHI_Static NAMES
             ArrakisRHI HINTS "${CMAKE_BINARY_DIR}/Arrakis/Source/RHI"
)

set_target_properties(ArrakisRHIVulkan  
                     PROPERTIES 
                     RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/Arrakis/Source/Engine")

target_link_libraries(ArrakisRHIVulkan ArrakisRHI)
