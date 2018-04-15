add_library(ArrakisRHI SHARED 
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDynamicRHI.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisGPUDefragAllocator.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRHI.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisFrameGraphResource.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDynamicRHIW32.cxx
)

include(GenerateExportHeader)
generate_export_header(ArrakisRHI)

target_include_directories(ArrakisRHI PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/Public
                                      INTERFACE
            ${CMAKE_CURRENT_SOURCE_DIR}/Public/ArrakisFrameGraphResource.h
                                      PUBLIC
            ${CMAKE_BINARY_DIR}/Arrakis/Source/RHI #antipattern
)

set_target_properties(ArrakisRHI
                      PROPERTIES
                      DEFINE_SYMBOL "ArrakisRHI_EXPORTS"
)

set_target_properties(ArrakisRHI  
                     PROPERTIES 
                     RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/Arrakis/Source/Engine")

target_link_libraries(ArrakisRHI)