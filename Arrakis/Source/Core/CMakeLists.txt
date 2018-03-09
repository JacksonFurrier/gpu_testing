add_library(ArrakisCore STATIC #smt. here
)

target_include_directories(ArrakisCore PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}/Windows
            ${CMAKE_CURRENT_SOURCE_DIR}/Containers
)

target_link_libraries(ArrakisCore)