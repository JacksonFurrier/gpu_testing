add_executable(ArrakisEngine
    Private/Arrakis.cxx
    Private/ArrakisShellW32.cxx
    Public/ArrakisShell.h
    Public/ArrakisShellW32.h
)

target_link_libraries(ArrakisEngine PUBLIC
    ArrakisConfig
    ArrakisRHIVulkan
    ArrakisRenderer
    )

set_target_properties(ArrakisEngine 
    PROPERTIES RUNTIME_OUTPUT_NAME "Arrakis")