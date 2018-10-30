# TODO:MP apply ThirdParty flags and defines on this directory

if(NOT ARRAKIS_DebugCMake)
    set(CMAKE_CXX_FLAGS "-w") # disable warnings from third party
endif()

set(BUILD_SHARED_LIBS OFF)
set(CMAKE_BUILD_WITH_INSTALL_RPATH ON)

set(ARRAKIS_MESSAGE_QUIET ON) # We dont care about much of third party messages

add_subdirectory("dcmtk.github" EXCLUDE_FROM_ALL)