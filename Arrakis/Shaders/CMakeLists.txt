set(API_NAME "Vulkan" CACHE STRING "API name to use when building")
#Set LunarG VulkanSDK directory
#Set shader support both CL and GL 

if(WIN32)
file(GLOB SHADER_FILES *.frag *.vert *.comp *.tese *.geom *.tesc)
set(SHADER_FILES_GLOBAL  "${SHADER_FILES}" CACHE INTERNAL "SHADER_FILES")

elseif(UNIX)
    
else(WIN32)
    message("unknown platform")
endif(WIN32)
