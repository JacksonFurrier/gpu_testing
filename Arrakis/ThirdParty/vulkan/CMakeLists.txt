add_library(ThirdParty-vulkan INTERFACE)

target_link_libraries(ThirdParty-vulkan 
    INTERFACE ThirPartyConfig)

target_include_directories(ThirdParty-vulkan
    INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/Vulkan-Headers-sdk-1.1.82.0/include")
