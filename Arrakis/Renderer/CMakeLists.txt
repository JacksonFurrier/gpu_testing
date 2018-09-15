add_library(ArrakisRenderer
    Private/ArrakisFrameGraph.cxx
    Private/ArrakisFrameGraphAssembler.cxx
    Private/ArrakisFrameGraphBlackBoard.cxx
    Private/ArrakisFrameGraphBuilder.cxx
    Private/ArrakisFrameGraphExecutor.cxx
    Private/ArrakisImGuiRenderModule.cxx
    Private/ArrakisMaterialManager.cxx
    Private/ArrakisMeshManager.cxx
    Private/ArrakisModuleResource.cxx
    Private/ArrakisPhotonTracerModule.cxx
    Private/ArrakisRenderer.cxx
    Private/ArrakisRenderModule.cxx
    Private/ArrakisVolumeConfig.cxx
    Private/ArrakisVolumeData.cxx
    Public/ArrakisFrameGraph.h
    Public/ArrakisFrameGraphAssembler.h
    Public/ArrakisFrameGraphBlackBoard.h
    Public/ArrakisFrameGraphBuilder.h
    Public/ArrakisFrameGraphExecutor.h
    Public/ArrakisImGuiRenderModule.h
    Public/ArrakisMaterialManager.h
    Public/ArrakisModuleResource.h
    Public/ArrakisPhotonTracerModule.h
    Public/ArrakisPipelineReflection.h
    Public/ArrakisRenderer.h
    Public/ArrakisRenderPassResource.h
    Public/ArrakisVolumeConfig.h
    Public/ArrakisVolumeData.h
  )

target_link_libraries(ArrakisRenderer
    PUBLIC
        ArrakisConfig
        ArrakisCore
        ArrakisRHI
    PRIVATE
        ArrakisShaders
    )

arrakis_generate_and_apply_export_header(ArrakisRenderer)


if("${CMAKE_SYSTEM_NAME}" STREQUAL "Linux")
    target_link_libraries(ArrakisRenderer PRIVATE "stdc++fs")
endif()
