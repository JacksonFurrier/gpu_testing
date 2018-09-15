function(arrakis_target_generate_sources Target GENERATE SPVFile HPPFile HPPResourcesFile FROM ShaderFile)
    get_target_property(glslangValidatorExec ThirdParty-glslangValidator IMPORTED_LOCATION)
    add_custom_command(OUTPUT ${SPVFile}
        COMMAND "${glslangValidatorExec}" -V -o "${SPVFile}" "${CMAKE_CURRENT_SOURCE_DIR}/${ShaderFile}"
        MAIN_DEPENDENCY "${CMAKE_CURRENT_SOURCE_DIR}/${ShaderFile}"
        DEPENDS ThirdParty-glslangValidator
        COMMENT "Generate ${SPVFile} file."
        VERBATIM)
    get_target_property(spirvCrossExec ThirdParty-SPIRV-Cross IMPORTED_LOCATION)
    add_custom_command(OUTPUT "${HPPFile}" "${HPPResourcesFile}"
        COMMAND "${spirvCrossExec}" --cpp --output "${HPPFile}" "${CMAKE_CURRENT_BINARY_DIR}/${SPVFile}"
        MAIN_DEPENDENCY "${CMAKE_CURRENT_BINARY_DIR}/${SPVFile}"
        DEPENDS ThirdParty-SPIRV-Cross
        COMMENT "Generate ${HPPFile}, ${HPPResourcesFile} files."
        VERBATIM)
    add_custom_target("GeneratedFrom${ShaderFile}"
        DEPENDS ${SPVFile}
                ${HPPFile}
                ${HPPResourcesFile})
    add_dependencies(${Target} "GeneratedFrom${ShaderFile}")
endfunction(arrakis_target_generate_sources)

###
###

add_library(ArrakisShaders INTERFACE)

target_link_libraries(ArrakisShaders INTERFACE 
    ArrakisConfig
    )

arrakis_target_generate_sources(ArrakisShaders
    GENERATE LightMapBuilder.comp.spv LightMapBuilderComp.h LightMapBuilderCompResources.h
    FROM LightMapBuilder.comp)
arrakis_target_generate_sources(ArrakisShaders
    GENERATE PhotonEmission.comp.spv PhotonEmissionComp.h PhotonEmissionCompResources.h
    FROM PhotonEmission.comp)
arrakis_target_generate_sources(ArrakisShaders
    GENERATE PhotonTracer.comp.spv PhotonTracerComp.h PhotonTracerCompResources.h
    FROM PhotonTracer.comp)
arrakis_target_generate_sources(ArrakisShaders
    GENERATE Test.frag.spv TestFrag.h TestFragResources.h
    FROM Test.frag)
arrakis_target_generate_sources(ArrakisShaders
    GENERATE Test.vert.spv TestVert.h TestVertResources.h
    FROM Test.vert)
arrakis_target_generate_sources(ArrakisShaders
    GENERATE Visibility.frag.spv VisibilityFrag.h VisibilityFragResources.h
    FROM Visibility.frag)
arrakis_target_generate_sources(ArrakisShaders
    GENERATE Visibility.vert.spv VisibilityVert.h VisibilityVertResources.h
    FROM Visibility.vert)
