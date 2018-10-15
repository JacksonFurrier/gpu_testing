add_library(ThirdParty-stb INTERFACE)

# target_link_libraries(ThirdParty-dcmtk 
#    INTERFACE ThirdPartyConfig)

target_include_directories(ThirdParty-stb
    SYSTEM INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/stbimage)