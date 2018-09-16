add_library(ThirdParty.Catch2 INTERFACE)

target_link_libraries(ThirdParty.Catch2 INTERFACE ThirParty.Config)

target_include_directories(ThirdParty.Catch2 
    INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/Catch2.cathorg.github/single_include")