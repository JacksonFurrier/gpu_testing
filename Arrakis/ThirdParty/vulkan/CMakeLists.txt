add_library(ThirdParty-vulkan_headers INTERFACE)

target_link_libraries(ThirdParty-vulkan_headers 
    INTERFACE ThirPartyConfig)

target_include_directories(ThirdParty-vulkan_headers
    INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/Vulkan-Headers-sdk-1.1.82.0/include")
