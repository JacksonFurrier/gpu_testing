cmake_minimum_required(VERSION 3.11)

LIST(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake")
include(Toolchain)

project(Arrakis LANGUAGES CXX)

set(ARRAKIS_DUMMYLIB "${PROJECT_SOURCE_DIR}/CMake/dummylib.cxx")

include(ThirdPartyGet)

enable_testing()

include_directories(
	${CMAKE_CURRENT_SOURCE_DIR}
	${CMAKE_CURRENT_BINARY_DIR})

add_subdirectory(Config)
add_subdirectory(Core)
add_subdirectory(Engine)
add_subdirectory(RHI)
add_subdirectory(RHIVulkan)
add_subdirectory(Renderer)
add_subdirectory(Shaders)

add_subdirectory(ThirdParty/spirv_cross)
add_subdirectory(ThirdParty/glm)
add_subdirectory(ThirdParty/vulkan)
