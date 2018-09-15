add_library(ThirdParty-glm INTERFACE)

target_link_libraries(ThirdParty-glm INTERFACE ThirPartyConfig)

target_include_directories(ThirdParty-glm
    INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/glm.g-truc.github")

