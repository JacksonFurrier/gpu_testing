#########
# Threads
#########

# TODO: why is it needed?

find_package(Threads REQUIRED)

add_library(ThirdParty-Threads STATIC IMPORTED)

set_target_properties(ThirdParty-Threads PROPERTIES IMPORTED_LOCATION "${CMAKE_THREAD_LIBS_INIT}")