cmake_minimum_required(VERSION 3.12)

LIST(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake")


project(Arrakis 
	VERSION 0.1.0
	HOMEPAGE_URL "https://gitlab.com/ZenoVisionLimited/Arrakis"
	LANGUAGES NONE # being set in Toolchain files
	)


include(BuildOption) # must precede BuildConfig

include(ArrakisFunctions)
arrakis_include_user_cmake_file() # must precede Toolchain

include(Toolchain) # must precede LANGUAGES: thats why project(... LANGUAGES NONE)

include(ArrakisConfig)

enable_testing()

add_subdirectory(ThirdParty/Catch2)
add_subdirectory(ThirdParty/glm)
add_subdirectory(ThirdParty/glslang)
add_subdirectory(ThirdParty/sdl2)
add_subdirectory(ThirdParty/spirv-cross)
add_subdirectory(ThirdParty/Vulkan-Headers)

# third parties must precede dependencies

add_subdirectory(Common)
add_subdirectory(Core)
add_subdirectory(Engine)
add_subdirectory(RHI)
add_subdirectory(RHIVulkan)
add_subdirectory(Shaders)
add_subdirectory(Renderer)
