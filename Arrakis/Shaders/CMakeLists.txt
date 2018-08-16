set(API_NAME "Vulkan" CACHE STRING "API name to use when building")
#Set LunarG VulkanSDK directory
#Set shader support both CL and GL 



file(GLOB SHADER_FILES *.frag *.vert *.comp *.tese *.geom *.tesc)
set(SHADER_FILES_GLOBAL  "${SHADER_FILES}" CACHE INTERNAL "SHADER_FILES")


#Add here code to generate C++ code from GLSL/HLSL
include(GetShaderName)

set(glslang_validator_cmd "glslangValidator.exe") #Add function for checking this
set(spirv_cross_cmd "spirv-cross.exe")

add_custom_command(OUTPUT )

foreach (SHADER_FILE ${SHADER_FILES_GLOBAL})
	GetShaderName(${SHADER_FILE} SHADER_NAME)
	set(shader_conv ${SHADER_NAME}.spv)
	
	execute_process(COMMAND ${glslang_validator_cmd} -H -V -o ${shader_conv} ${SHADER_FILE}
	WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated
	RESULT_VARIABLE glslang_validator_result
	OUTPUT_VARIABLE glslang_validator_ver)
		
	#Begin format string	
	string(LENGTH ${SHADER_NAME} SHADER_NAME_LENGTH)
	
	STRING(REGEX MATCH "[A-z]+" SHADER_NAME_TRANS ${SHADER_NAME})
	string(SUBSTRING ${SHADER_NAME_TRANS} 0 1 FIRST_LETTER)
	string(TOUPPER ${FIRST_LETTER} FIRST_LETTER)
	string(REGEX REPLACE "^.(.*)" "${FIRST_LETTER}\\1" SHADER_NAME_TRANS_FORMATTED "${SHADER_NAME_TRANS}")
			
	MATH(EXPR SHADER_NAME_LENGTH "${SHADER_NAME_LENGTH}-4")
	string(SUBSTRING ${SHADER_NAME} ${SHADER_NAME_LENGTH} -1 SHADER_TYPE)
	
	STRING(REPLACE "\." "" SHADER_TYPE_TRANS ${SHADER_TYPE})
	string(SUBSTRING ${SHADER_TYPE_TRANS} 0 1 FIRST_LETTER)
	string(TOUPPER ${FIRST_LETTER} FIRST_LETTER)
	string(REGEX REPLACE "^.(.*)" "${FIRST_LETTER}\\1" SHADER_TYPE_TRANS_FORMATTED "${SHADER_TYPE_TRANS}")
	string(CONCAT SHADER_NAME_FINAL ${SHADER_NAME_TRANS_FORMATTED} ${SHADER_TYPE_TRANS_FORMATTED})		
	#End format string	
	
	#set resource filenames
	set(SHADER_NAME_RESOURCE_FINAL "${SHADER_NAME_FINAL}Resources")

	execute_process(COMMAND ${spirv_cross_cmd} --cpp --output ${SHADER_NAME_FINAL}.h ${shader_conv}
	WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated
	RESULT_VARIABLE spirv_cross_result
	OUTPUT_VARIABLE spirv_cross_ver)

	#copy all generated shaders and their resources to the Renderer!
	configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated/${SHADER_NAME_FINAL}.h ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/Renderer/Generated/${SHADER_NAME_FINAL}.h COPYONLY)
	configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated/${SHADER_NAME_RESOURCE_FINAL}.h ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/Renderer/Generated/${SHADER_NAME_RESOURCE_FINAL}.h COPYONLY)

	if(CMAKE_DEBUG)
		MESSAGE(STATUS "shader_conv:" ${shader_conv})
		MESSAGE(STATUS "glslang_validator_cmd:" ${glslang_validator_cmd})
		MESSAGE(STATUS "glslang_validator_arg:" ${glslang_validator_arg})			
		MESSAGE(STATUS "working_dir:" ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated)			
		MESSAGE(STATUS "glslang_validator_result:" ${glslang_validator_result})			
		MESSAGE(STATUS "glslang_validator_ver:" ${glslang_validator_ver})						
		MESSAGE(STATUS "spirv_cross_result:" ${spirv_cross_result})			
		MESSAGE(STATUS "spirv_cross_ver:" ${spirv_cross_ver})		
	endif()
	
	set(shader_conv "")
	set(glslang_validator_arg "")
endforeach ()


#bad globbo
file(GLOB CONVERTED_SHADER_FILES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated/ ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated/*.h)

foreach (SHADER_FILE ${CONVERTED_SHADER_FILES})
	set(converted_shader_files_relative "${converted_shader_files_relative}" ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated/${SHADER_FILE})
endforeach ()

if(CMAKE_DEBUG)
			MESSAGE(STATUS "folder: " ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated/)
			MESSAGE(STATUS "converted_shader_files: " ${CONVERTED_SHADER_FILES})
			MESSAGE(STATUS "converted_shader_files_relative: " ${converted_shader_files_relative})
endif()