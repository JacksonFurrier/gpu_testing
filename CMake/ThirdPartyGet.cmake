include(FetchContent)

FetchContent_Declare(
  sdl2
  URL https://www.libsdl.org/release/SDL2-devel-2.0.8-VC.zip
)

FetchContent_Declare(
  catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG master
)

FetchContent_GetProperties(sdl2)
if(NOT sdl2_POPULATED)
  FetchContent_Populate(sdl2)  
endif()

FetchContent_GetProperties(catch2)
if(NOT catch2_POPULATED)
  FetchContent_Populate(catch2)
endif()

