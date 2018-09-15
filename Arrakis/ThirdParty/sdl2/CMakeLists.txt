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

elseif("${CMAKE_SYSTEM_NAME}" STREQUAL "Linux")

    add_library(ThirdParty-SDL2 STATIC IMPORTED GLOBAL)
    #target_include_directories(ThirdParty-SDL2 INTERFACE "/usr/include/SDL2")
    set_target_properties(ThirdParty-SDL2 PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "/usr/include/SDL2"
        IMPORTED_LOCATION "/usr/lib/x86_64-linux-gnu/libSDL2.so"
        )

else()

    message(WARNING "TODO: need sdl2")

endif()