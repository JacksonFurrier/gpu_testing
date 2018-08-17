add_library(ThirdParty_vulkan INTERFACE)

target_link_libraries(ThirdParty_vulkan 
    INTERFACE ThirPartyConfig)

target_include_directories(ThirdParty_vulkan
    INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

