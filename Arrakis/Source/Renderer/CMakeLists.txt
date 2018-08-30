add_library(ArrakisRenderer SHARED
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisFrameGraph.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisFrameGraphAssembler.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisFrameGraphBlackBoard.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisImGuiRenderModule.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisPhotonTracerModule.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderModule.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisFrameGraphBuilder.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisFrameGraphExecutor.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/TestAPI.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisModuleResource.cxx
            ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisMeshManager.cxx
)

include(GenerateExportHeader)
generate_export_header(ArrakisRenderer)

target_include_directories(ArrakisRenderer PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}/Public
            #${CMAKE_CURRENT_SOURCE_DIR}/Generated
            ${CMAKE_CURRENT_SOURCE_DIR}/Generated_modified #just for testing
            ${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty #antipattern
            ${PROJECT_SOURCE_DIR}/Arrakis/Source #antipattern
            ${PROJECT_SOURCE_DIR}/Arrakis/Source/RHI/Public #antipattern
            ${PROJECT_SOURCE_DIR}/Arrakis/Source/Core/Public
            ${CMAKE_BINARY_DIR}/Arrakis/Source/RHI
            ${CMAKE_BINARY_DIR}/Arrakis/Source/Renderer #antipattern
)

target_include_directories(ArrakisRenderer PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/Private
)

find_library(ArrakisRHI_Static NAMES
             ArrakisRHI HINTS "${CMAKE_BINARY_DIR}/Arrakis/Source/RHI"
)

find_package(Threads REQUIRED)

set_target_properties(ArrakisRenderer
                      PROPERTIES
                      DEFINE_SYMBOL "ArrakisRenderer_EXPORTS"
)

set_target_properties(ArrakisRenderer  
                     PROPERTIES 
                     RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/Arrakis/Source/Engine")

target_link_libraries(ArrakisRenderer ArrakisRHI ${CMAKE_THREAD_LIBS_INIT} ArrakisCore)