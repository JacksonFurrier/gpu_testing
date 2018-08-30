add_library(ArrakisCore STATIC 
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/Windows/LibraryUtilitiesWindows.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/Timer.cxx
)

target_include_directories(ArrakisCore PUBLIC
                           ${CMAKE_CURRENT_SOURCE_DIR}/Public
)

target_compile_options(ArrakisCore INTERFACE "/std:c++17")
target_link_libraries(ArrakisCore)