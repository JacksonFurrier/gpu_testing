add_executable(Arrakis
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisAsyncUploadVulkan.cxx 
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisMemPool.cxx 
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDataStreamManager.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisEntityTable.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/Components/ArrakisCNSPolynomialComponent.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/Entities/ArrakisCExpansionEntity.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/Entities/ArrakisEntity.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisComponent.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisComputeObject.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisComputeObjectVulkan.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisComputePrimitive.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisComputePrimitiveVulkan.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDataTable.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisDebugVulkan.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisFactory.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisGUI.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisImGUI.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisImGuiRendererVulkan.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisModelLoader.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderCore.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderer.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderInfo.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderingPrimitiveVulkan.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderingSimulation.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderObjectVulkan.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisRenderThreadPool.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisShaderManagerVulkan.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisShellW32.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisThreadingBase.cxx
               ${CMAKE_CURRENT_SOURCE_DIR}/Private/ArrakisWindowHandlerW32.cxx #ugly
               ${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/imGui/imgui.cpp
               ${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/imGui/imgui_demo.cpp
               ${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/imGui/imgui_draw.cpp
               ${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/tinyfiledialogs/tinyfiledialogs.c
)

target_include_directories(Arrakis PRIVATE
                           ${CMAKE_CURRENT_SOURCE_DIR}/Public
                           ${CMAKE_CURRENT_SOURCE_DIR}/Public/Classes
                           ${CMAKE_CURRENT_SOURCE_DIR}/Public/Components
                           ${CMAKE_CURRENT_SOURCE_DIR}/Public/Entities
                           ${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty
)

add_library(glslangd STATIC IMPORTED)
set_target_properties(glslangd PROPERTIES IMPORTED_LOCATION  "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/glslangd.lib")

add_library(HLSLd STATIC IMPORTED)
set_target_properties(HLSLd PROPERTIES IMPORTED_LOCATION  "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/HLSLd.lib")

add_library(OGLCompilerd STATIC IMPORTED)
set_target_properties(OGLCompilerd PROPERTIES IMPORTED_LOCATION  "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/OGLCompilerd.lib")

add_library(OSDependentd STATIC IMPORTED)
set_target_properties(OSDependentd PROPERTIES IMPORTED_LOCATION  "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/OSDependentd.lib")

add_library(SPIRVd STATIC IMPORTED)
set_target_properties(SPIRVd PROPERTIES IMPORTED_LOCATION  "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/SPIRVd.lib")

add_library(SPIRV-Tools STATIC IMPORTED)
set_target_properties(SPIRV-Tools PROPERTIES IMPORTED_LOCATION  "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/SPIRV-Tools.lib")

add_library(vulkan-1 STATIC IMPORTED)
set_target_properties(vulkan-1 PROPERTIES IMPORTED_LOCATION  "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/vulkan-1.lib")

add_library(assimp-vc140-mtd STATIC IMPORTED)
set_target_properties(assimp-vc140-mtd PROPERTIES IMPORTED_LOCATION  "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/assimp/lib/assimp-vc140-mtd.lib")

add_library(zlibstaticd STATIC IMPORTED)
set_target_properties(zlibstaticd PROPERTIES IMPORTED_LOCATION  "${PROJECT_SOURCE_DIR}/Arrakis/Source/ThirdParty/assimp/lib/zlibstaticd.lib")

if(WIN32)
	target_link_libraries(Arrakis PRIVATE vulkan-1 SPIRV-Tools SPIRVd OSDependentd OGLCompilerd HLSLd glslangd assimp-vc140-mtd zlibstaticd)
else(UNIX)
	target_link_libraries(Arrakis PRIVATE vulkan-1 SPIRV-Tools SPIRVd OSDependentd OGLCompilerd HLSLd glslangd assimp-vc140-mtd zlibstaticd)
endif()