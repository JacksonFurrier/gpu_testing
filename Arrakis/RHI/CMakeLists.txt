add_library(ArrakisRHI SHARED 
    Private/ArrakisDynamicRHI.cxx
    Private/ArrakisGPUDefragAllocator.cxx
    Private/ArrakisRHI.cxx
    Private/ArrakisFrameGraphResource.cxx
    Private/ArrakisDynamicRHIW32.cxx
    Private/ArrakisWindow.cxx
    Private/ArrakisRHIContext.cxx
)

include(GenerateExportHeader)
generate_export_header(ArrakisRHI)

target_include_directories(ArrakisRHI 
    PUBLIC  Public
            ${CMAKE_CURRENT_BINARY_DIR}
            ${SDL2_INCLUDE_DIR}
)

set_target_properties(ArrakisRHI
    PROPERTIES
    DEFINE_SYMBOL "ArrakisRHI_EXPORTS"
)

set_target_properties(ArrakisRHI  
    PROPERTIES 
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/Arrakis/Source/Engine")

target_link_libraries(ArrakisRHI PRIVATE ${SDL2_LIBRARY})