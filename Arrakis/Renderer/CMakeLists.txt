add_library(Renderer
    Private/FrameGraph.cxx
    Private/FrameGraphAssembler.cxx
    Private/FrameGraphBlackBoard.cxx
    Private/FrameGraphBuilder.cxx
    Private/FrameGraphExecutor.cxx
    Private/ImGuiRenderModule.cxx
    Private/MaterialManager.cxx
    Private/MeshManager.cxx
    Private/ModuleResource.cxx
    Private/PhotonTracerModule.cxx
    Private/Renderer.cxx
    Private/RenderModule.cxx
    Private/VolumeConfig.cxx
    Private/VolumeData.cxx
    Public/FrameGraph.h
    Public/FrameGraphAssembler.h
    Public/FrameGraphBlackBoard.h
    Public/FrameGraphBuilder.h
    Public/FrameGraphExecutor.h
    Public/ImGuiRenderModule.h
    Public/MaterialManager.h
    Public/ModuleResource.h
    Public/PhotonTracerModule.h
    Public/PipelineReflection.h
    Public/Renderer.h
    Public/RenderPassResource.h
    Public/VolumeConfig.h
    Public/VolumeData.h
  )

target_link_libraries(Renderer
    PUBLIC
        Config
        Core
        RHI
    PRIVATE
        Shaders        
        ThirdParty.stb
        ThirdParty.SDL2.Image
        ThirdParty.SDL2
    )

arrakis_generate_and_apply_export_header(Renderer)


if("${CMAKE_SYSTEM_NAME}" STREQUAL "Linux")
    target_link_libraries(Renderer PRIVATE "stdc++fs")
endif()
