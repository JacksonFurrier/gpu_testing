add_library(ArrakisRenderer SHARED
    Private/ArrakisFrameGraph.cxx
    Private/ArrakisFrameGraphAssembler.cxx
    Private/ArrakisFrameGraphBlackBoard.cxx
    Private/ArrakisFrameGraphBuilder.cxx
    Private/ArrakisFrameGraphExecutor.cxx
    Private/ArrakisImGuiRenderModule.cxx
    Private/ArrakisMeshManager.cxx
    Private/ArrakisModuleResource.cxx
    Private/ArrakisPhotonTracerModule.cxx
    Private/ArrakisRenderModule.cxx
    Private/TestAPI.cxx
    Public/ArrakisFrameGraph.h
    Public/ArrakisFrameGraphAssembler.h
    Public/ArrakisFrameGraphBlackBoard.h
    Public/ArrakisFrameGraphBuilder.h
    Public/ArrakisFrameGraphExecutor.h
    Public/ArrakisImGuiRenderModule.h
    Public/ArrakisModuleResource.h
    Public/ArrakisPhotonTracerModule.h
    Public/ArrakisPipelineReflection.h
    Public/ArrakisRenderer.h
    Public/ArrakisRenderPassResource.h
  )

target_link_libraries(ArrakisRenderer PUBLIC
    ArrakisConfig
    ArrakisCore
    ArrakisRHI
    ArrakisShaders
    #ThirdParty-Threads
    )

include(GenerateExportHeader)
generate_export_header(ArrakisRenderer)
target_compile_definitions(ArrakisRHI PRIVATE ArrakisRenderer_EXPORTS)
