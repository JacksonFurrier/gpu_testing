add_library(ArrakisRHI SHARED 
	Private/ArrakisDynamicRHI.cxx
	Private/ArrakisDynamicRHIW32.cxx
	Private/ArrakisFrameGraphResource.cxx
	Private/ArrakisGPUDefragAllocator.cxx
	Private/ArrakisRHI.cxx
	Private/ArrakisRHIContext.cxx
	Private/ArrakisWindow.cxx
	Public/ArrakisBuffer.h
	Public/ArrakisDescriptorPool.h
	Public/ArrakisDescriptorSet.h
	Public/ArrakisDescriptorSetLayout.h
	Public/ArrakisDescriptorWrite.h
	Public/ArrakisDynamicRHI.h
	Public/ArrakisFrameGraphMutableResource.h
	Public/ArrakisFrameGraphResource.h
	Public/ArrakisGPUDefragAllocator.h
	Public/ArrakisPipeline.h
	Public/ArrakisPipelineLayout.h
	Public/ArrakisRHI.h
	Public/ArrakisRHIContext.h
	Public/ArrakisSampler.h
	Public/ArrakisShaderStageInfo.h
	Public/ArrakisShaderTransformed.h
	Public/ArrakisTexture.h
	Public/ArrakisWindow.h
	)

target_link_libraries(ArrakisRHI PUBLIC
    ArrakisConfig
    ThirdParty_SDL2)

include(GenerateExportHeader)
generate_export_header(ArrakisRHI)
target_compile_definitions(ArrakisRHI PRIVATE ArrakisRHI_EXPORTS)
