add_executable(Engine
    Private/Arrakis.cxx
    Private/ArrakisShellW32.cxx
    Public/ArrakisShell.h
    Public/ArrakisShellW32.h
)

target_link_libraries(Engine PUBLIC
    Config
    RHIVulkan
    Renderer
    )

set_target_properties(Engine 
    PROPERTIES RUNTIME_OUTPUT_NAME "Arrakis")