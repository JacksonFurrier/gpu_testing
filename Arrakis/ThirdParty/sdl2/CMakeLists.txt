if("${CMAKE_SYSTEM_NAME}" STREQUAL "Windows")

add_library(ThirdParty-SDL2 STATIC IMPORTED GLOBAL)

set_target_properties(ThirdParty-SDL2 PROPERTIES IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/SDL2.lib")

target_include_directories(ThirdParty-SDL2 INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/include")

add_custom_command(OUTPUT "${CMAKE_BINARY_DIR}/SDL2.dll"
    COMMAND "${CMAKE_COMMAND}" -E copy "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/SDL2.dll" "${CMAKE_BINARY_DIR}/SDL2.dll"
    MAIN_DEPENDENCY "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/SDL2.dll"
    COMMENT "Copying SDL2.dll"
    )

add_custom_target(ThirdParty-SDL2-Copy
    DEPENDS "${CMAKE_BINARY_DIR}/SDL2.dll"
    )

add_dependencies(ThirdParty-SDL2 ThirdParty-SDL2-Copy)

else()

    message(WARNING "TODO: need sdl2")

endif()