add_executable(Arrakis
    Private/Arrakis.cxx
    Private/ArrakisShellW32.cxx
    Public/ArrakisShell.h
    Public/ArrakisShellW32.h
)

target_link_libraries(Arrakis PUBLIC ArrakisConfig)

#TODO: ez minek van itt?
if(WIN32)
	target_link_libraries(Arrakis)
endif()