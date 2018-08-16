set(API_NAME "Vulkan" CACHE STRING "API name to use when building")
#Set LunarG VulkanSDK directory
#Set shader support both CL and GL 

add_library(Shaders
	${CMAKE_HOME_DIRECTORY}/CMake/dummycpp.cpp
	)

add_library(Arrakis::Shaders ALIAS Shaders)

target_include_directories(Shaders 
	PUBLIC ${CMAKE_CURRENT_BINARY_DIR})


function(GenerateSources Target GENERATE SPVFile HPPFile HPPResourceFile FROM ShaderFile)
	add_custom_command(OUTPUT ${SPVFile}
		COMMAND glslangValidator.exe -H -V -o ${SPVFile} ${CMAKE_CURRENT_SOURCE_DIR}/${ShaderFile})
	add_custom_command(OUTPUT ${HPPFile} ${HPPResourcesFile}
		COMMAND spirv-cross.exe --cpp --output ${HPPFile} ${CMAKE_CURRENT_BINARY_DIR}/${SPVFile}
		DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/${SPVFile})
	target_sources(${Target}
		PUBLIC	${SPVFile}
				${HPPFile}
				${HPPResourcesFile}
		)
endfunction()

GenerateSources(Shaders
	GENERATE LightMapBuilder.comp.spv LightMapBuilderComp.h LightMapBuilderCompResources.h
	FROM LightMapBuilder.comp)
GenerateSources(Shaders
	GENERATE PhotonEmission.comp.spv PhotonEmissionComp.h PhotonEmissionCompResources.h
	FROM PhotonEmission.comp)
GenerateSources(Shaders
	GENERATE PhotonTracer.comp.spv PhotonTracerComp.h PhotonTracerCompResources.h
	FROM PhotonTracer.comp)
GenerateSources(Shaders
	GENERATE Visibility.frag.spv VisibilityFrag.h VisibilityFragResources.h
	FROM Visibility.frag)
GenerateSources(Shaders
	GENERATE Visibility.vert.spv VisibilityVert.h VisibilityVertResources.h
	FROM Visibility.vert)
