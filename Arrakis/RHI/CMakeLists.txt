add_library(ArrakisRHI 
	Private/ArrakisFrameGraphResource.cxx	
	Private/ArrakisRHI.cxx
	Private/ArrakisRHIContext.cxx
	Private/ArrakisWindow.cxx
	Private/ArrakisGPUAllocator.cxx
	Public/ArrakisBuffer.h
	Public/ArrakisDescriptorPool.h
	Public/ArrakisDescriptorSet.h
	Public/ArrakisDescriptorSetLayout.h
	Public/ArrakisDescriptorWrite.h
	Public/ArrakisDynamicRHI.h
	Public/ArrakisFrameGraphMutableResource.h
	Public/ArrakisFrameGraphResource.h	
	Public/ArrakisPipeline.h
	Public/ArrakisPipelineLayout.h
	Public/ArrakisRHI.h
	Public/ArrakisRHIContext.h
	Public/ArrakisSampler.h
	Public/ArrakisShaderStageInfo.h
	Public/ArrakisShaderTransformed.h
	Public/ArrakisTexture.h
	Public/ArrakisWindow.h
	Public/ArrakisGPUAllocator.h
	)

target_link_libraries(ArrakisRHI PUBLIC
    ArrakisConfig)

arrakis_generate_and_apply_export_header(ArrakisRHI)