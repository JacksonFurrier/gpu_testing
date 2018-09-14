add_library(ThirdParty-catch2 INTERFACE)

target_include_directories(ThirdParty-catch2 INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/Catch2-2.3.0/single_include")