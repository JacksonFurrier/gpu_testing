cmake_minimum_required(VERSION 3.7)

#if(WIN32)	
	set(vcvarsall "vcvarsall.bat")	
	set (vcvars_param "amd64")
	execute_process(COMMAND ${vcvarsall} ${vcvarsparam} WORKING_DIRECTORY
					"${CMAKE_CURRENT_SOURCE_DIR}" RESULT_VARIABLE vcvarshallres OUTPUT_VARIABLE
					vcvarshallsource)
	MESSAGE(STATUS "vcvarshall.bat: " ${vcvarshallsource})
	MESSAGE(STATUS "vcvarshall.bat: " ${vcvarshallres})
	
	set(listvars "set")
	add_custom_target(COMMAND cmd /c ${vcvarsall.bat})
	MESSAGE(STATUS "listvars: " ${vcvarshallsource})
	MESSAGE(STATUS "listvars: " ${vcvarshallres})
	
#endif()

set(CMAKE_C_COMPILER "C:/Program Files/LLVM/bin/clang-cl.exe")
set(CMAKE_C_LINK_EXECUTABLE "C:/Program Files/LLVM/bin/lld-link.exe")

set(CMAKE_CXX_COMPILER "C:/Program Files/LLVM/bin/clang-cl.exe")
set(CMAKE_CXX_LINK_EXECUTABLE "C:/Program Files/LLVM/bin/lld-link.exe")


set_property(GLOBAL PROPERTY USE_FOLDERS ON)

option(ENABLE_AMD_EXTENSIONS "Enables support of AMD-specific extensions" ON)
option(ENABLE_AMD_RYZEN_OPT "Enable Ryzen optimiziation" OFF) # add compiler flags for CLANG/LLVM

option(ENABLE_NV_EXTENSIONS "Enables support of Nvidia-specific extensions" OFF) # TODO ADD GPU INFORMATION UP FRONT

option(ENABLE_INTEL_OPT "Enable Intel CPU optimiziation " OFF) # add compiler flags for CLANG/LLVM

option(CMAKE_DEBUG "Enable CMake debugging" OFF)

enable_testing()

set(CMAKE_INSTALL_PREFIX "install" CACHE STRING "prefix")

project(Arrakis)

if(ENABLE_AMD_EXTENSIONS)
    add_definitions(-DAMD_EXTENSIONS)
endif(ENABLE_AMD_EXTENSIONS)

if(ENABLE_NV_EXTENSIONS)
    add_definitions(-DNV_EXTENSIONS)
endif(ENABLE_NV_EXTENSIONS)

if(ENABLE_AMD_RYZEN_OPT)
    add_definitions(-DENABLE_RYZEN_OPT)
endif(ENABLE_AMD_RYZEN_OPT)

if(WIN32)
    set(CMAKE_DEBUG_POSTFIX "d")
    #include(ChooseMSVCCRT.cmake) #LLVM-vs2014
elseif(UNIX)    
else(WIN32)
    message("unknown platform")
endif(WIN32)

message("unknown platform")
if(${CMAKE_CXX_COMPILER_ID} MATCHES "Clang")	
	#do something about LLVM/Clang
endif()

# We depend on these for later projects, so they should come first.
add_subdirectory(Arrakis)

MESSAGE(STATUS "*Adding custom build types...")

if(CMAKE_CONFIGURATION_TYPES)
   set(CMAKE_CONFIGURATION_TYPES Debug Release UnityDebug)
   set(CMAKE_CONFIGURATION_TYPES "${CMAKE_CONFIGURATION_TYPES}" CACHE STRING
     "Reset the configurations to what we need"
     FORCE)
endif()

SET( CMAKE_CXX_FLAGS_UNITYDEBUG ${CMAKE_CXX_FLAGS_UNITYDEBUG} "" CACHE STRING
    "Flags used by the C++ compiler during maintainer builds."
    FORCE )
SET( CMAKE_C_FLAGS_UNITYDEBUG ${CMAKE_C_FLAGS_UNITYDEBUG} "" CACHE STRING
    "Flags used by the C compiler during maintainer builds."
    FORCE )
SET( CMAKE_EXE_LINKER_FLAGS_UNITYDEBUG ${CMAKE_EXE_LINKER_FLAGS_UNITYDEBUG}
    "" CACHE STRING
    "Flags used for linking binaries during maintainer builds."
    FORCE )
SET( CMAKE_SHARED_LINKER_FLAGS_UNITYDEBUG ${CMAKE_SHARED_LINKER_FLAGS_UNITYDEBUG}
    "" CACHE STRING
    "Flags used by the shared libraries linker during maintainer builds."
    FORCE )
MARK_AS_ADVANCED(
    CMAKE_CXX_FLAGS_UNITYDEBUG
    CMAKE_C_FLAGS_UNITYDEBUG
    CMAKE_EXE_LINKER_FLAGS_UNITYDEBUG
    CMAKE_SHARED_LINKER_FLAGS_UNITYDEBUG)

if(CMAKE_DEBUG)
	MESSAGE(STATUS "CMAKE_CONFIGURATION_TYPE:" ${CMAKE_CONFIGURATION_TYPES})
endif()

#INCLUDE(UnityBuild.cmake)

#ENABLE_UNITY_BUILD(ArrakisUnity SOURCES_GLOBAL 11 cxx)

#Add here code to generate C++ code from GLSL/HLSL

include(GetShaderName.cmake)

if(WIN32)		
	set(glslang_validator_cmd "glslangValidator.exe") #Add function for checking this
	set(spirv_cross_cmd "SPIRV-Cross.exe")
	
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
		
		execute_process(COMMAND ${spirv_cross_cmd} --cpp --output ${SHADER_NAME_FINAL}.h ${shader_conv}
		WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated
		RESULT_VARIABLE spirv_cross_result
		OUTPUT_VARIABLE spirv_cross_ver)
		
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
	
endif()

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

# target_include_directories(ArrakisTest PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty>
# 											  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/>
# 											  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/RHI/Public>)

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
# set_target_properties(gmockd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/googletest/gmock.lib")

# add_library(gmockd_main STATIC IMPORTED)
# set_target_properties(gmockd_main PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/googletest/gmock_main.lib")

# add_library(gtestd STATIC IMPORTED)
# set_target_properties(gtestd PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/googletest/gtest.lib")

# add_library(gtestd_main STATIC IMPORTED)
# set_target_properties(gtestd_main PROPERTIES IMPORTED_LOCATION  "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Source/ThirdParty/googletest/gtest_main.lib")

# target_link_libraries(ArrakisTest spirv_cross_cored spirv_cross_cpp spirv_cross_glsl spirv_cross_msl gmockd gmockd_main gtestd gtestd_main)

# add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated/)
# source_group("Pipeline" REGULAR_EXPRESSION "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Pipeline/*")
# source_group("Shaders" REGULAR_EXPRESSION "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Generated/*")
# source_group("Tests" REGULAR_EXPRESSION "${CMAKE_CURRENT_SOURCE_DIR}/Arrakis/Test/Unit_Tests/*")




