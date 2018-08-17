add_library(ThirdParty_spirv_cross INTERFACE)

target_link_libraries(ThirdParty_spirv_cross 
    INTERFACE
        ThirPartyConfig
        ThirdParty_glm)

target_include_directories(ThirdParty_spirv_cross
    INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
