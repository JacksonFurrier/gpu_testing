if("${CMAKE_SYSTEM_NAME}" STREQUAL "Windows")

    add_library(ThirdParty.SDL2 STATIC IMPORTED GLOBAL)
    add_library(ThirdParty.SDL2.Image STATIC IMPORTED GLOBAL)

    set_target_properties(ThirdParty.SDL2 PROPERTIES IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/SDL2.lib")
    set_target_properties(ThirdParty.SDL2.Image PROPERTIES IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/SDL2_image.lib" )

    target_include_directories(ThirdParty.SDL2 SYSTEM INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/include") #SAME FOR SDL2/SDL2IMAGE

    add_custom_command(OUTPUT "${CMAKE_BINARY_DIR}/SDL2.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/SDL2.dll" "${CMAKE_BINARY_DIR}/SDL2.dll"
        MAIN_DEPENDENCY "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/SDL2.dll"
        COMMENT "Copying SDL2.dll"
        )

    add_custom_target(ThirdParty.SDL2-Copy
        DEPENDS "${CMAKE_BINARY_DIR}/SDL2.dll"
        )

    add_dependencies(ThirdParty.SDL2 ThirdParty.SDL2-Copy)

    add_custom_command(OUTPUT "${CMAKE_BINARY_DIR}/SDL2_image.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/SDL2_image.dll" "${CMAKE_BINARY_DIR}/SDL2_image.dll"
        MAIN_DEPENDENCY "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/SDL2_image.dll"
        COMMENT "Copying SDL2_image.dll"
        )

    add_custom_target(ThirdParty.SDL2.Image-Copy
        DEPENDS "${CMAKE_BINARY_DIR}/SDL2_image.dll"
        )

    add_dependencies(ThirdParty.SDL2.Image ThirdParty.SDL2.Image-Copy)

    add_custom_command(OUTPUT "${CMAKE_BINARY_DIR}/libtiff-5.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/libtiff-5.dll" "${CMAKE_BINARY_DIR}/libtiff-5.dll"
        MAIN_DEPENDENCY "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/libtiff-5.dll"
        COMMENT "Copying libtiff-5.dll"
        )

    add_custom_target(ThirdParty.libtiff-Copy
        DEPENDS "${CMAKE_BINARY_DIR}/libtiff-5.dll"
        )

    add_dependencies(ThirdParty.SDL2.Image ThirdParty.libtiff-Copy)

    add_custom_command(OUTPUT "${CMAKE_BINARY_DIR}/libjpeg-9.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/libjpeg-9.dll" "${CMAKE_BINARY_DIR}/libjpeg-9.dll"
        MAIN_DEPENDENCY "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/libjpeg-9.dll"
        COMMENT "Copying libjpeg-9.dll"
        )

    add_custom_target(ThirdParty.libjpeg-Copy
        DEPENDS "${CMAKE_BINARY_DIR}/libjpeg-9.dll"
        )

    add_dependencies(ThirdParty.SDL2.Image ThirdParty.libjpeg-Copy)

    add_custom_command(OUTPUT "${CMAKE_BINARY_DIR}/zlib1.dll"
        COMMAND "${CMAKE_COMMAND}" -E copy "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/zlib1.dll" "${CMAKE_BINARY_DIR}/zlib1.dll"
        MAIN_DEPENDENCY "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/lib/x64/zlib1.dll"
        COMMENT "Copying zlib1.dll"
        )

    add_custom_target(ThirdParty.zlib1-Copy
        DEPENDS "${CMAKE_BINARY_DIR}/zlib1.dll"
        )

    add_dependencies(ThirdParty.SDL2.Image ThirdParty.zlib1-Copy)

#TODO manage more OS'es

elseif("${CMAKE_SYSTEM_NAME}" STREQUAL "Linux")

    find_path(ARRAKIS_SDL2_LIB_DIR "libSDL2.so"
        HINTS "/usr/lib/x86_64-linux-gnu"
        DOC "SDL2 library directory."
        )

    find_path(ARRAKIS_SDL2_INCLUDE_DIR "SDL.h"
        HINTS "/usr/include/SDL2"
        DOC "SDL2 include directory."
        )

    if(NOT EXISTS "${ARRAKIS_SDL2_LIB_DIR}/libSDL2.so" OR NOT EXISTS "${ARRAKIS_SDL2_INCLUDE_DIR}/SDL.h")
        message(WARNING "!!! Warning: Couldn't find SDL2, but it is faked for building. !!!")
    else()
        add_library(ThirdParty.SDL2 STATIC IMPORTED GLOBAL)
        set_target_properties(ThirdParty.SDL2 PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "/usr/include/SDL2"
            IMPORTED_LOCATION "/usr/lib/x86_64-linux-gnu/libSDL2.so"
            )
    endif()

else()

    message(WARNING "!!! Warning: SDL2 doesnt really work on MACOS, it is just faked for build reasons !!!")
    add_library(ThirdParty.SDL2
        Fake-SDL2/Fake-SDL2-lib.cxx
    )
    target_include_directories(ThirdParty.SDL2 SYSTEM PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/SDL2-2.0.8/include")
    
endif()