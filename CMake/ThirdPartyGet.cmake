include(FetchContent)

FetchContent_Declare(
  sdl2
  URL https://www.libsdl.org/release/SDL2-2.0.8.zip
)

FetchContent_GetProperties(sdl2)
if(NOT sdl2_POPULATED)
  FetchContent_Populate(sdl2)
  add_subdirectory(${sdl2_SOURCE_DIR} ${sdl2_BINARY_DIR})
endif()

