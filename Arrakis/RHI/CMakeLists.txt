add_library(RHI 
	Private/FrameGraphResource.cxx	
	Private/RHI.cxx
	Private/RHIContext.cxx
	Private/Window.cxx
	Private/GPUAllocator.cxx
	Public/Buffer.h
	Public/DescriptorPool.h
	Public/DescriptorSet.h
	Public/DescriptorSetLayout.h
	Public/DescriptorWrite.h
	Public/DynamicRHI.h
	Public/FrameGraphMutableResource.h
	Public/FrameGraphResource.h	
	Public/Pipeline.h
	Public/PipelineLayout.h
	Public/RHI.h
	Public/RHIContext.h
	Public/Sampler.h
	Public/ShaderStageInfo.h
	Public/ShaderTransformed.h
	Public/Texture.h
	Public/Window.h
	Public/GPUAllocator.h
	)

target_link_libraries(RHI PUBLIC
	Config
	)

arrakis_generate_and_apply_export_header(RHI)