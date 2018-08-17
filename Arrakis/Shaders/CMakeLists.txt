function(GenerateSources Target GENERATE SPVFile HPPFile HPPResourcesFile FROM ShaderFile)
    add_custom_command(OUTPUT ${SPVFile}
        COMMAND glslangValidator.exe -H -V -o "${SPVFile}" "${CMAKE_CURRENT_SOURCE_DIR}/${ShaderFile}"
        MAIN_DEPENDENCY "${CMAKE_CURRENT_SOURCE_DIR}/${ShaderFile}"
        COMMENT "Generate ${SPVFile} file."
        VERBATIM)
    add_custom_command(OUTPUT "${HPPFile}" "${HPPResourcesFile}"
        COMMAND spirv-cross.exe --cpp --output "${HPPFile}" "${CMAKE_CURRENT_BINARY_DIR}/${SPVFile}"
        MAIN_DEPENDENCY "${CMAKE_CURRENT_BINARY_DIR}/${SPVFile}"
        COMMENT "Generate ${HPPFile}, ${HPPResourcesFile} files."
        VERBATIM)
    add_custom_target("GeneratedFrom${ShaderFile}"
        DEPENDS ${SPVFile}
                ${HPPFile}
                ${HPPResourcesFile})
    add_dependencies(${Target} "GeneratedFrom${ShaderFile}")
endfunction()


add_library(ArrakisShaders INTERFACE)

target_link_libraries(ArrakisShaders INTERFACE 
    ArrakisConfig
    ThirdParty_spirv_cross)

GenerateSources(ArrakisShaders
    GENERATE LightMapBuilder.comp.spv LightMapBuilderComp.h LightMapBuilderCompResources.h
    FROM LightMapBuilder.comp)
GenerateSources(ArrakisShaders
    GENERATE PhotonEmission.comp.spv PhotonEmissionComp.h PhotonEmissionCompResources.h
    FROM PhotonEmission.comp)
GenerateSources(ArrakisShaders
    GENERATE PhotonTracer.comp.spv PhotonTracerComp.h PhotonTracerCompResources.h
    FROM PhotonTracer.comp)
GenerateSources(ArrakisShaders
    GENERATE Visibility.frag.spv VisibilityFrag.h VisibilityFragResources.h
    FROM Visibility.frag)
GenerateSources(ArrakisShaders
    GENERATE Visibility.vert.spv VisibilityVert.h VisibilityVertResources.h
    FROM Visibility.vert)
