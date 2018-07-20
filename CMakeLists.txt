cmake_minimum_required(VERSION 3.11)

LIST(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/CMake/") 

include(Toolchain)

#Global settings for optimization 
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

option(vEnableAMDExtenesions "Enables support of AMD-specific extensions" OFF)
option(vEnableAMDOptimization "Enable Ryzen optimiziation" OFF) # add compiler flags for CLANG/LLVM

option(vEnableNVExtensions "Enables support of Nvidia-specific extensions" OFF) # TODO ADD GPU INFORMATION UP FRONT

option(vEnableIntelOptimization "Enable Intel CPU optimiziation " OFF) # add compiler flags for CLANG/LLVM

option(CMAKE_DEBUG "Enable CMake debugging" OFF)

if(vEnableAMDExtenesions)
	add_definitions(-DAMD_EXTENSIONS)
endif(vEnableAMDExtenesions)

if(vEnableNVExtensions)
	add_definitions(-DNV_EXTENSIONS)
endif(vEnableNVExtensions)

if(vEnableAMDOptimization)
	add_definitions(-DENABLE_RYZEN_OPT)
endif(vEnableAMDOptimization)

set(CMAKE_DEBUG_POSTFIX "d")

project(Arrakis CXX)

include(ThirdPartyGet)
include(ThirdPartyFind)
configure_file("${CMAKE_BINARY_DIR}/_deps/sdl2-src/lib/x64/SDL2.dll" "${CMAKE_BINARY_DIR}/Arrakis/Source/Engine/SDL2.dll" COPYONLY) #copy SDL2 dll

add_subdirectory(Arrakis)

#Add here code to generate C++ code from GLSL/HLSL
include(GetShaderName)

#if(WIN32)
	set(glslang_validator_cmd "glslangValidator.exe") #Add function for checking this
	set(spirv_cross_cmd "spirv-cross.exe")
	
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
	
#endif()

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

# set(unit_test_files ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Unit_Tests/cube_test.cxx)

# add_executable(ArrakisTest ${converted_shader_files_relative} ${unit_test_files} ${pipeline_files})

# set_property(TARGET ArrakisTest PROPERTY FOLDER ArrakisTest)

# add_library(spirv_cross_cored STATIC IMPORTED)
# set_target_properties(spirv_cross_cored PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/spirv-cross-core.lib")

# add_library(spirv_cross_cpp STATIC IMPORTED)
# set_target_properties(spirv_cross_cpp PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/spirv-cross-cpp.lib")
	
# add_library(spirv_cross_glsl STATIC IMPORTED)
# set_target_properties(spirv_cross_glsl PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/spirv-cross-glsl.lib")

# add_library(spirv_cross_msl STATIC IMPORTED)
# set_target_properties(spirv_cross_msl PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/vulkan/spirv-cross-msl.lib")

# add_library(gmockd STATIC IMPORTED)
# set_target_properties(gmockd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/googletest/gmockd.lib")

# add_library(gmock_maind STATIC IMPORTED)
# set_target_properties(gmock_maind PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/googletest/gmock_maind.lib")

# add_library(gtestd STATIC IMPORTED)
# set_target_properties(gtestd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/googletest/gtestd.lib")

# add_library(gtest_maind STATIC IMPORTED)
# set_target_properties(gtest_maind PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/googletest/gtest_maind.lib")

# target_link_libraries(ArrakisTest spirv_cross_cored spirv_cross_cpp spirv_cross_glsl spirv_cross_msl gtestd gtest_maind gmockd gmock_maind)

# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated/)
# source_group("Pipeline" REGULAR_EXPRESSION "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Pipeline/*")
# source_group("Shaders" REGULAR_EXPRESSION "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated/*")
# source_group("Tests" REGULAR_EXPRESSION "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Unit_Tests/*")

# target_include_directories(
# ArrakisTest PUBLIC 
# $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty>
# $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/>
# $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/RHI/Public>
# )



