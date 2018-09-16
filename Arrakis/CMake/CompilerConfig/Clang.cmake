add_library(CommonConfig INTERFACE)


set(OS_DEPENDENT_PREFIX "")
if(${CMAKE_SYSTEM_NAME} STREQUAL Windows)
    set(OS_DEPENDENT_PREFIX "SHELL:-Xclang ")
endif()


target_compile_options(CommonConfig INTERFACE 
    "${OS_DEPENDENT_PREFIX}-std=c++17"
    "${OS_DEPENDENT_PREFIX}-fcolor-diagnostics"
    "-ferror-limit=10" #something is wrong with this, does not need prefix
    )

target_compile_definitions(CommonConfig INTERFACE
    "_DEBUG"
    "UNICODE"
    "_UNICODE"
    )

###
###

#add_library()