add_executable(Arrakis
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisAsyncUploadVulkan.cxx 
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisMemPool.cxx 
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDataStreamManager.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisEntityTable.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/Components/ArrakisCNSPolynomialComponent.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/Entities/ArrakisCExpansionEntity.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/Entities/ArrakisEntity.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisComponent.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisComputeObject.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisComputeObjectVulkan.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisComputePrimitive.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisComputePrimitiveVulkan.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDataTable.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDebugVulkan.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisFactory.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisGUI.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisImGUI.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisImGuiRendererVulkan.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisModelLoader.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderCore.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderer.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderInfo.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderingPrimitiveVulkan.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderingSimulation.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderObjectVulkan.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderThreadPool.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisShaderManagerVulkan.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisShellW32.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisThreadingBase.cxx
               #${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisWindowHandlerW32.cxx #ugly
               #${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/imGui/imgui.cpp
               #${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/imGui/imgui_demo.cpp
               #${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/imGui/imgui_draw.cpp
               #${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/tinyfiledialogs/tinyfiledialogs.c
)

target_include_directories(Arrakis PRIVATE
                           ${CMAKE_CURRENT_SOURCE_DIR}/Public
                           ${CMAKE_CURRENT_SOURCE_DIR}/Public/Classes
                           ${CMAKE_CURRENT_SOURCE_DIR}/Public/Components
                           ${CMAKE_CURRENT_SOURCE_DIR}/Public/Entities
                           ${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty #add RHI and Renderer                           
                           ${PROJECT_SOURCE_DIR}/Arrakis/Source/Renderer/Public
                           ${PROJECT_SOURCE_DIR}/Arrakis/Source/RHI/Public
                           ${PROJECT_SOURCE_DIR}/Arrakis/Source/Core/Public
                           ${CMAKE_BINARY_DIR}/Arrakis/Source/RHI #for export symbols
)

find_library(glslang NAMES
             glslangd HINTS "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan"                                 
)

find_library(HLSL NAMES
             HLSLd HINTS "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan"
)

find_library(OGLCompiler NAMES
             OGLCompilerd HINTS "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan"                                 
)

find_library(OSDependent NAMES
             OSDependentd HINTS "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan"                                 
)

find_library(SPIRV NAMES
             SPIRVd HINTS "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan"                                 
)

find_library(SPIRV_Tools NAMES
             SPIRV-Tools HINTS "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan"                                 
)

find_library(vulkan_1 NAMES
             vulkan-1 HINTS "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan"                                 
)

find_library(assimp_vc140_mt NAMES
             assimp-vc140-mtd HINTS "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/assimp/lib"
)

find_library(zlibstatic NAMES
             zlibstaticd HINTS "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/assimp/lib"
)

# find_library(ArrakisRHI_Static NAMES
#              ArrakisRHId HINTS "${CMAKE_BINARY_DIR}/Arrakis/Source/RHI"                                 
# )

if(WIN32)
	target_link_libraries(Arrakis PRIVATE ${vulkan_1} ${SPIRV_Tools} ${SPIRV} ${OSDependent} ${OGLCompiler} ${HLSL} ${glslang} ${assimp_vc140_mt} ${zlibstatic})
endif()