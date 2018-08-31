include(FetchContent)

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
