add_library(ThirdParty-vulkan_headers INTERFACE)

target_link_libraries(ThirdParty-vulkan_headers 
    INTERFACE ThirPartyConfig)

target_include_directories(ThirdParty-vulkan_headers
    INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/Vulkan-Headers-sdk-1.1.82.0/include")

if(NOT DEFINED ENV{VULKAN_SDK})
    message(WARNING "Couldn't find Vulkan SKD. Beside it compiles you won't be able to run the application! Are you a newcommer? Install it! (And the source be with you!)")
endif()