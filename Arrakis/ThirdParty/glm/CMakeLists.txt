add_library(ThirdParty_glm INTERFACE)

target_link_libraries(ThirdParty_glm 
    INTERFACE ThirPartyConfig)

target_include_directories(ThirdParty_glm
    INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

