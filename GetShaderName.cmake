# Copyright (c) 2017 - ... Adam Istvan Szucs

function(GetShaderName SHADER_PATH_SOURCE SHADER_NAME_SOURCE)	
	if(SHADER_PATH_SOURCE MATCHES "(.*)Shaders/(.*)")		
		string(REGEX REPLACE "(.*)/Shaders/(.*)"  "\\2" SHADER_NAME_TYPED
				"${SHADER_PATH_SOURCE}")
				
		if(CMAKE_DEBUG)
			MESSAGE(STATUS "SHADER_NAME_TYPED: " ${SHADER_NAME_TYPED})			
		endif()
		
		set(${SHADER_NAME_SOURCE} ${SHADER_NAME_TYPED} PARENT_SCOPE)
	endif()
endfunction()