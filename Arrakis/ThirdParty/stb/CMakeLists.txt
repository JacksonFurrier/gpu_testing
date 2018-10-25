add_library(ThirdParty.stb INTERFACE)

target_link_libraries(ThirdParty.stb 
    INTERFACE ThirParty.Config)

target_include_directories(ThirdParty.stb INTERFACE 
    "${CMAKE_CURRENT_SOURCE_DIR}/stb.nothings.github"    
    )
