include(FetchContent)

#######
# SDL2
#######

FetchContent_Declare(
  sdl2
  URL https://www.libsdl.org/release/SDL2-devel-2.0.8-VC.zip
)

FetchContent_GetProperties(sdl2)
if(NOT sdl2_POPULATED)
  FetchContent_Populate(sdl2)  
endif()

find_package(SDL2 REQUIRED)

add_library(ThirdParty-SDL2 STATIC IMPORTED)

list(GET SDL2_LIBRARY 1 SDL2_LIB)
if(NOT ${SDL2_LIB} MATCHES "SDL2.lib$")
    message(FATAL_ERROR "Something has changed.")
endif()

set_target_properties(ThirdParty-SDL2 PROPERTIES IMPORTED_LOCATION "${SDL2_LIB}")

target_include_directories(ThirdParty-SDL2 INTERFACE "${SDL2_INCLUDE_DIR}")

get_filename_component(SDL2_LIBDIR "${SDL2_LIB}" DIRECTORY)

file(COPY "${SDL2_LIBDIR}/SDL2.dll" DESTINATION "${CMAKE_BINARY_DIR}")


########
# catch2
########

FetchContent_Declare(
  catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG "v2.3.0"
)

FetchContent_GetProperties(catch2)
if(NOT catch2_POPULATED)
  FetchContent_Populate(catch2)
endif()

add_library(ThirdParty-catch2 INTERFACE)

target_include_directories(ThirdParty-catch2 INTERFACE "${catch2_SOURCE_DIR}/single_include")

#########
# Threads
#########

# TODO: why is it needed?

find_package(Threads REQUIRED)

add_library(ThirdParty-Threads STATIC IMPORTED)

set_target_properties(ThirdParty-Threads PROPERTIES IMPORTED_LOCATION "${CMAKE_THREAD_LIBS_INIT}")
