add_executable(Engine
    Private/Arrakis.cxx
    Private/ShellW32.cxx
    Public/Shell.h
    Public/ShellW32.h
)

target_link_libraries(Engine PUBLIC
    Config
    RHIVulkan
    Renderer
    )

set_target_properties(Engine 
    PROPERTIES RUNTIME_OUTPUT_NAME "Arrakis")