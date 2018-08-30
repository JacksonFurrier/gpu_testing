add_library(ArrakisRHIVulkan SHARED 
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisBufferVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDebugVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDescriptorPoolVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDescriptorSetLayoutVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDescriptorSetVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDescriptorWriteVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDeviceVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDeviceVulkan.h
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDynamicRHIVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisLayersVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisLoaderVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRHIVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRHiVulkanPrivate.h
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisShaderStageInfoVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisPipelineLayoutVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisPipelineVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderContextVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRHIContextVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisMemoryVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisCommandBufferVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisCommandQueueVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisQueueManagerVulkan.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisWindowVulkan.cxx
)

include(GenerateExportHeader)
generate_export_header(ArrakisRHIVulkan)

target_include_directories(ArrakisRHIVulkan PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}/Public
            ${PROJECT_SOURCE_DIR}/Arrakis/Source/RHI/Public
                                            PRIVATE
            ${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty
            ${CMAKE_BINARY_DIR}/Arrakis/Source/RHI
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

target_link_libraries(ArrakisRHIVulkan PRIVATE ${SDL2_LIBRARY} ArrakisRHI ArrakisCore)

#target_link_libraries(ArrakisRHIVulkan )
