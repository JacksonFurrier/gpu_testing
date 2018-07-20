project(ArrakisTests VERSION 0.1.0)

include(CTest)
enable_testing()

set(CATCH2_INCLUDE_DIR "${CMAKE_BINARY_DIR}/_deps/CATCH2-src/single_include/catch2") #TODO
include_directories(${CATCH2_INCLUDE_DIR})

include_directories(../Source/Core/Public)
include_directories(../Source/ThirdParty)

add_subdirectory(AML)

add_test(NAME "Linalg" COMMAND linalgtest)