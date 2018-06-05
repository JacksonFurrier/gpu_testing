set(API_NAME "Vulkan" CACHE STRING "API name to use when building")
#Set LunarG VulkanSDK directory
#Set shader support both CL and GL 

add_subdirectory(Shaders)
add_subdirectory(Source/Engine/Public)
add_subdirectory(Source/Engine/Private)
add_subdirectory(Source/Thirdparty/imGui)
add_subdirectory(Source/Thirdparty/tinyfiledialogs)
add_subdirectory(Source/RHI/Public)
add_subdirectory(Source/RHI/Private)

if(WIN32)
    #TODO add_subdirectory(Components)
	#TODO add_subdirectory(Entities)
elseif(UNIX)
    #TODO
else(WIN32)
    message("unknown platform")
endif(WIN32)

set(SOURCES
	#Components/ TODO
	Source/Engine/Private/ArrakisAsyncUploadVulkan.cxx 
	Source/Engine/Private/ArrakisMemPool.cxx 
	Source/Engine/Private/ArrakisDataStreamManager.cxx
	Source/Engine/Private/ArrakisEntityTable.cxx
	Source/Engine/Private/Components/ArrakisCNSPolynomialComponent.cxx
	Source/Engine/Private/Entities/ArrakisCExpansionEntity.cxx
	Source/Engine/Private/Entities/ArrakisEntity.cxx
	Source/Engine/Private/ArrakisComponent.cxx
	Source/Engine/Private/ArrakisComputeObject.cxx
	Source/Engine/Private/ArrakisComputeObjectVulkan.cxx
	Source/Engine/Private/ArrakisComputePrimitive.cxx
	Source/Engine/Private/ArrakisComputePrimitiveVulkan.cxx
	Source/Engine/Private/ArrakisDataTable.cxx
	Source/Engine/Private/ArrakisDebugVulkan.cxx
	Source/Engine/Private/ArrakisFactory.cxx
	Source/Engine/Private/ArrakisGUI.cxx
	Source/Engine/Private/ArrakisImGUI.cxx
	Source/Engine/Private/ArrakisImGuiRendererVulkan.cxx
	Source/Engine/Private/ArrakisModelLoader.cxx
	Source/Engine/Private/ArrakisRenderCore.cxx
	Source/Engine/Private/ArrakisRenderInfo.cxx
	Source/Engine/Private/ArrakisRenderingPrimitiveVulkan.cxx
	Source/Engine/Private/ArrakisRenderingSimulation.cxx
	Source/Engine/Private/ArrakisRenderObjectVulkan.cxx
	Source/Engine/Private/ArrakisRenderThreadPool.cxx
	Source/Engine/Private/ArrakisShaderManagerVulkan.cxx
	Source/Engine/Private/ArrakisShellW32.cxx
	Source/Engine/Private/ArrakisThreadingBase.cxx
	Source/Engine/Private/ArrakisWindowHandlerW32.cxx
	Source/RHI/Private/ArrakisFrameGraph.cxx
	Source/RHI/Private/ArrakisFrameGraphBlackBoard.cxx
	Source/RHI/Private/ArrakisFrameGraphResource.cxx
	Source/RHI/Private/ArrakisImGuiRenderModule.cxx	
	Source/RHI/Private/ArrakisShaderTransformed.cxx
	Source/RHI/Private/ArrakisFrameGraphBuilder.cxx	
	Source/RHI/Private/ArrakisFrameGraphAssembler.cxx
	Source/RHI/Private/ArrakisGPUDefragAllocator.cxx
	Source/RHI/Private/ArrakisRHI.cxx
	Source/RHI/Private/ArrakisDynamicRHI.cxx
	Source/RHI/Private/TestAPI.cxx	
	Source/RHIVulkan/Private/ArrakisDynamicRHIVulkan.cxx
	Source/RHIVulkan/Private/ArrakisRHIVulkanPrivate.h
	Source/RHIVulkan/Private/ArrakisRHIVulkan.cxx
	Source/Engine/Private/ArrakisVolumeData.cxx
	Source/Engine/Private/ArrakisLightManager.cxx
	Source/Engine/Private/ArrakisPhotonTracer.cxx
	Source/Engine/Private/ArrakisMeshManager.cxx
	Source/Engine/Private/ArrakisPhotonTracerVulkan.cxx
	Source/Engine/Private/ArrakisTools.cxx
	Source/Engine/Private/ArrakisTimeManager.cxx
	Source/Engine/Private/ArrakisMain.cxx
	Source/Engine/Private/ArrakisMaterialManager.cxx
	Source/Engine/Private/ArrakisVolumeConfig.cxx
	)
	
set(SOURCES_GLOBAL ${SOURCES} PARENT_SCOPE)
IF(CMAKE_DEBUG)
	MESSAGE( STATUS "SOURCES_GLOBAL: " ${SOURCES} )
ENDIF()	
	
set(HEADERS
	Source/Engine/Public/ArrakisAsyncUploadVulkan.h 
	Source/Engine/Public/Classes/ArrakisComponent.h
	Source/Engine/Public/Classes/Arrakisentity.h
	Source/Engine/Public/Classes/ArrakisDelegate.inl 
	Source/Engine/Public/Classes/ArrakisDelegate.h 
	Source/Engine/Public/Classes/ArrakisDelegateMacros.h 
	Source/Engine/Public/Classes/ArrakisMemPool.h 
	Source/Engine/Public/ArrakisDataStreamManager.h	
	Source/Engine/Public/ArrakisEntityTable.h
	Source/Engine/Public/Components/ArrakisCNSPolynomialComponent.h
	Source/Engine/Public/Entities/ArrakisCExpansionEntity.h
	Source/Engine/Public/ArrakisBackBuffer.h
	Source/Engine/Public/ArrakisCamera.h
	Source/Engine/Public/ArrakisComputeObject.h
	Source/Engine/Public/ArrakisComputeObjectVulkan.h
	Source/Engine/Public/ArrakisComputePrimitive.h
	Source/Engine/Public/ArrakisComputePrimitiveVulkan.h
	Source/Engine/Public/ArrakisDataTable.h
	Source/Engine/Public/ArrakisDebugVulkan.h	
    Source/Engine/Public/ArrakisFactory.h
    Source/Engine/Public/ArrakisFileTypes.h
    Source/Engine/Public/ArrakisFrameBuffer.h
	Source/Engine/Public/ArrakisGUI.h
	Source/Engine/Public/ArrakisImGui.h
	Source/Engine/Public/ArrakisImGuiRendererVulkan.h
	Source/Engine/Public/ArrakisFrameBuffer.h
	Source/Engine/Public/ArrakisInputHandler.h
	Source/Engine/Public/ArrakisModelLoader.h
	Source/Engine/Public/ArrakisObject.h
	Source/Engine/Public/ArrakisPyramid.h
	Source/Engine/Public/ArrakisReflection.h
	Source/Engine/Public/ArrakisRenderConnection.h
	Source/Engine/Public/ArrakisRenderContext.h
	Source/Engine/Public/ArrakisRenderContextVulkan.h
	Source/Engine/Public/ArrakisRenderCore.h
	Source/Engine/Public/ArrakisRenderImagesVulkan.h
	Source/Engine/Public/ArrakisRenderInfo.h
	Source/Engine/Public/ArrakisRenderInfoImpl.h
	Source/Engine/Public/ArrakisRenderingPrimitive.h
	Source/Engine/Public/ArrakisRenderingPrimitiveVulkan.h
	Source/Engine/Public/ArrakisRenderingSimulation.h
	Source/Engine/Public/ArrakisRenderObject.h
	Source/Engine/Public/ArrakisRenderObjectVulkan.h
	Source/Engine/Public/ArrakisShaderManagerVulkan.h
	Source/Engine/Public/ArrakisShaderParamBlock.h
	Source/Engine/Public/ArrakisShaderSourceImpl.h
	Source/Engine/Public/ArrakisShaderSourceVulkan.h
	Source/Engine/Public/ArrakisShell.h
	Source/Engine/Public/ArrakisShellW32.h
	Source/Engine/Public/ArrakisThreadingBase.h
	Source/Engine/Public/ArrakisWindowHandler.h
	Source/Engine/Public/ArrakisWindowHandlerW32.h #fix me for later usage or compile it .lib or .dll	
	Source/Engine/Public/ArrakisVulkanCommon.h
	Source/ThirdParty/imGui/imgui.cpp
	Source/ThirdParty/imGui/imgui_demo.cpp
	Source/ThirdParty/imGui/imgui_draw.cpp
	Source/ThirdParty/tinyfiledialogs/tinyfiledialogs.c
	Source/RHI/Public/ArrakisFrameGraph.h
	Source/RHI/Public/ArrakisFrameGraphBlackBoard.h
	Source/RHI/Public/ArrakisFrameGraphBuilder.h
	Source/RHI/Public/ArrakisFrameGraphMutableResource.h
	Source/RHI/Public/ArrakisFrameGraphResource.h
	Source/RHI/Public/ArrakisImGuiRenderModule.h
	Source/RHI/Public/ArrakisPipelineReflection.h
	Source/RHI/Public/ArrakisRenderPassResource.h
	Source/RHI/Public/ArrakisShaderTransformed.h
	Source/RHI/Public/ArrakisFrameGraphAssembler.h
	Source/RHI/Public/ArrakisGPUDefragAllocator.h
	Source/RHI/Public/ArrakisRHI.h
	Source/RHI/Public/ArrakisDynamicRHI.h
	Source/RHIVulkan/Public/ArrakisDynamicRHIVulkan.h
	Source/RHIVulkan/Public/ArrakisRHIVulkan.h
	Source/Engine/Public/ArrakisVolumeData.h
	Source/Engine/Public/ArrakisLightManager.h
	Source/Engine/Public/ArrakisPhotonTracer.h
	Source/Engine/Public/ArrakisMeshManager.h
	Source/Engine/Public/ArrakisPhotonTracerVulkan.h
	Source/Engine/Public/ArrakisTools.h
	Source/Engine/Public/ArrakisTimeManager.h
	Source/Engine/Public/ArrakisMaterialManager.h
	Source/Engine/Public/ArrakisVolumeConfig.h
    )

if(CMAKE_DEBUG)
	MESSAGE( STATUS "SHADER_FILES: " ${SHADER_FILES_GLOBAL} )
ENDIF(CMAKE_DEBUG)

if(WIN32)  	
	add_executable(Arrakis ${SHADER_FILES_GLOBAL} ${SOURCES} ${HEADERS})	
endif(WIN32)

set_property(TARGET Arrakis PROPERTY FOLDER Arrakis)

#IMPORT glslangd TODO HANDLE DEBUG AND RELEASE 
add_library(glslangd STATIC IMPORTED)
set_target_properties(glslangd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/vulkan/glslangd.lib")

add_library(HLSLd STATIC IMPORTED)
set_target_properties(HLSLd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/vulkan/HLSLd.lib")

add_library(OGLCompilerd STATIC IMPORTED)
set_target_properties(OGLCompilerd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/vulkan/OGLCompilerd.lib")

add_library(OSDependentd STATIC IMPORTED)
set_target_properties(OSDependentd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/vulkan/OSDependentd.lib")

add_library(SPIRVd STATIC IMPORTED)
set_target_properties(SPIRVd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/vulkan/SPIRVd.lib")

add_library(SPIRV-Tools STATIC IMPORTED)
set_target_properties(SPIRV-Tools PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/vulkan/SPIRV-Tools.lib")

add_library(vulkan-1 STATIC IMPORTED)
set_target_properties(vulkan-1 PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/vulkan/vulkan-1.lib")

add_library(assimp-vc140-mtd STATIC IMPORTED)
set_target_properties(assimp-vc140-mtd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/assimp/lib/assimp-vc140-mtd.lib")

add_library(zlibstaticd STATIC IMPORTED)
set_target_properties(zlibstaticd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/assimp/lib/zlibstaticd.lib")

add_library(dcmimgle STATIC IMPORTED)
set_target_properties(dcmimgle PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/dcmtk/dcmimgle.lib")

add_library(dcmdata STATIC IMPORTED)
set_target_properties(dcmdata PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/dcmtk/dcmdata.lib")

add_library(oflog STATIC IMPORTED)
set_target_properties(oflog PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/dcmtk/oflog.lib")

add_library(ofstd STATIC IMPORTED)
set_target_properties(ofstd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty/dcmtk/ofstd.lib")



if(WIN32)	
	target_link_libraries(Arrakis vulkan-1 SPIRV-Tools SPIRVd OSDependentd OGLCompilerd HLSLd glslangd assimp-vc140-mtd zlibstaticd
				dcmimgle dcmdata oflog ofstd netapi32.lib wsock32.lib ws2_32.lib msvcprtd.lib Iphlpapi.lib)
else(UNIX)
	target_link_libraries(Arrakis vulkan-1 SPIRV-Tools SPIRVd OSDependentd OGLCompilerd HLSLd glslangd assimp-vc140-mtd zlibstaticd)
endif()

if(WIN32)
	set(STL_HEADERS "C:/Program Files (x86)/Microsoft Visual Studio/2017/Community/VC/Tools/MSVC/14.11.25503/include")
	set(WIN_HEADERS_SHARED "C:/Program Files (x86)/Windows Kits/10/Include/10.0.15063.0/shared")
	set(WIN_HEADERS_UCRT "C:/Program Files (x86)/Windows Kits/10/Include/10.0.15063.0/ucrt")
	set(WIN_HEADERS_UM "C:/Program Files (x86)/Windows Kits/10/Include/10.0.15063.0/um")
	set(WIN_HEADERS_WIN "C:/Program Files (x86)/Windows Kits/10/Include/10.0.15063.0/winrt")
	set(LIB_INTERFACE "C:/Program Files (x86)/Windows Kits/10/Lib/10.0.15063.0/um/x64")
endif()


if(UNIX)
	set(STL_HEADERS "/usr/include")
endif(UNIX)

target_include_directories(Arrakis PUBLIC
	$<BUILD_INTERFACE:${STL_HEADERS}>

if(WIN32)
	$<BUILD_INTERFACE:${WIN_HEADERS_SHARED}>
	$<BUILD_INTERFACE:${WIN_HEADERS_UCRT}>
	$<BUILD_INTERFACE:${WIN_HEADERS_UM}>
	$<BUILD_INTERFACE:${WIN_HEADERS_WIN}>
	$<BUILD_INTERFACE:${LIB_INTERFACE}> 
endif()

$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Source/Engine/Public>
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Source/Engine/Public/Classes>
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Source/Engine/Public/Components>
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Source/Engine/Public/Entities>
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Source/RHI/Public>
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Source/RHIVulkan/Public>
#Add thirdparty stuff here
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Source/ThirdParty>
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Test>
)

if(WIN32)
    source_group("Shaders" REGULAR_EXPRESSION "Arrakis/Shaders[^/]*")
    source_group("Source" REGULAR_EXPRESSION "Arrakis/Source[^/]*")
	source_group("Source\\Engine" REGULAR_EXPRESSION "Arrakis/Source/Engine/*")
	source_group("Source\\Engine\\Private" REGULAR_EXPRESSION "Arrakis/Source/Engine/Private/*")
	source_group("Source\\Engine\\Private\\Components" REGULAR_EXPRESSION "Arrakis/Source/Engine/Private/Components/*")
	source_group("Source\\Engine\\Private\\Entities" REGULAR_EXPRESSION "Arrakis/Source/Engine/Private/Entities/*")
	
	source_group("Source\\Engine\\Public" REGULAR_EXPRESSION "Arrakis/Source/Engine/Public/*")
	source_group("Source\\Engine\\Public\\Classes" REGULAR_EXPRESSION "Arrakis/Source/Engine/Public/Classes/*")
	source_group("Source\\Engine\\Public\\Components" REGULAR_EXPRESSION "Arrakis/Source/Engine/Public/Components/*")
	source_group("Source\\Engine\\Public\\Entities" REGULAR_EXPRESSION "Arrakis/Source/Engine/Public/Entities/*")
		
	source_group("ThirdParty" REGULAR_EXPRESSION "Arrakis/Source/ThirdParty/*")
	source_group("ThirdParty\\imGui" REGULAR_EXPRESSION "Arrakis/Source/ThirdParty/imGui/*")
	source_group("ThirdParty\\tinyfiledialogs" REGULAR_EXPRESSION "Arrakis/Source/ThirdParty/tinyfiledialogs/*")
endif(WIN32)