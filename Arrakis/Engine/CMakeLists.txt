add_executable(Arrakis
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/Arrakis.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisShellW32.cxx
)

target_include_directories(Arrakis PRIVATE
                           ${CMAKE_CURRENT_SOURCE_DIR}/Public
                           ${PROJECT_SOURCE_DIR}/Arrakis/Source/Renderer/Public
                           ${PROJECT_SOURCE_DIR}/Arrakis/Source/RHI/Public
                           ${PROJECT_SOURCE_DIR}/Arrakis/Source/Core/Public
                           ${CMAKE_BINARY_DIR}/Arrakis/Source/RHI #for export symbols
                           ${CMAKE_BINARY_DIR}/Arrakis/Source/Renderer #for export symbols
)

if(WIN32)
	target_link_libraries(Arrakis)
endif()