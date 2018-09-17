add_library(ThirdParty.Vulkan-Headers INTERFACE)

target_link_libraries(ThirdParty.Vulkan-Headers 
    INTERFACE ThirParty.Config)

target_include_directories(ThirdParty.Vulkan-Headers INTERFACE 
    "${CMAKE_CURRENT_SOURCE_DIR}/Vulkan-Headers.KhronosGroup.github/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include_wrapper"
    )
