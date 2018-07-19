include(FetchContent)

FetchContent_Declare(
  sdl2
  URL https://www.libsdl.org/release/SDL2-devel-2.0.8-VC.zip
)

FetchContent_GetProperties(sdl2)
if(NOT sdl2_POPULATED)
  FetchContent_Populate(sdl2)  
endif()

