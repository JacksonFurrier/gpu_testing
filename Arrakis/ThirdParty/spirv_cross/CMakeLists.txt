add_library(ThirdParty-spirv_cross INTERFACE)

target_link_libraries(ThirdParty-spirv_cross 
    INTERFACE
        ThirPartyConfig
        ThirdParty-glm
    )

target_include_directories(ThirdParty-spirv_cross
    INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
