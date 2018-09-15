add_library(ThirdParty-catch2 INTERFACE)

target_link_libraries(ThirdParty-catch2 INTERFACE ThirPartyConfig)

target_include_directories(ThirdParty-catch2 
    INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/Catch2.cathorg.github/single_include")