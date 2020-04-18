add_library(Config.Common INTERFACE)


set(OS_DEPENDENT_PREFIX "")
if(${CMAKE_SYSTEM_NAME} STREQUAL Windows)
    set(OS_DEPENDENT_PREFIX "SHELL:-Xclang ")
endif()


target_compile_options(Config.Common INTERFACE 
    #"/Zc:twoPhase"
    "${OS_DEPENDENT_PREFIX}-std=c++17"
    "${OS_DEPENDENT_PREFIX}-fcolor-diagnostics"
    #"${OS_DEPENDENT_PREFIX}-stdlib=libc++"
    #
    #"${OS_DEPENDENT_PREFIX}-Wmicrosoft-template"
    #"-ferror-limit=10" #something is wrong with this, does not need prefix
    )

target_compile_definitions(Config.Common INTERFACE
    "UNICODE"
    "_UNICODE"
    )

###
###

add_library(Config.Debug INTERFACE)
# TODO: replace MSDN flags
target_compile_definitions(Config.Debug INTERFACE
    "_DEBUG"
    "NDEBUG"
    )

###
###

add_library(Config.Release INTERFACE)
# TODO: replace MSDN flags

###

add_library(Config.ASAN INTERFACE)

target_compile_options(Config.ASAN INTERFACE 
    "${OS_DEPENDENT_PREFIX}-std=c++17"
    "${OS_DEPENDENT_PREFIX}-fsanitize=address"
    )

target_link_libraries(Config.ASAN INTERFACE
    "${OS_DEPENDENT_PREFIX}-fsanitize=address"
    "${OS_DEPENDENT_PREFIX}-fno-omit-frame-pointer"
    )