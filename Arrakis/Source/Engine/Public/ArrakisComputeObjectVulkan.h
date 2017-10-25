#pragma once

#include <memory>
#include <vector>
#include <array>

#include <vulkan/vulkan.h>

#include "ArrakisComputeObject.h"
#include "ArrakisRenderInfo.h"
#include "ArrakisRenderContextVulkan.h"
#include "ArrakisComputePrimitiveVulkan.h"


class ArrakisComputeObjectVulkan : public ArrakisComputeObject
{
public:
	using tPtr = std::shared_ptr<ArrakisComputeObjectVulkan>;
	using tConstPtr = std::shared_ptr<const ArrakisComputeObjectVulkan>;

	struct ComputeData
	{
		explicit ComputeData();
		ComputeData(uint32_t aSize);

		std::vector<VkFence> mFence;
		std::vector<VkBuffer> mBuffer;

		VkDescriptorSet mDescriptorSet;
	};

	explicit ArrakisComputeObjectVulkan(ArrakisRenderInfo::tPtr aInfoPtr, ArrakisRenderContextVulkan::tPtr aContextPtr);

	void Init();

	void Dispatch() const override;

	void DownloadData(); //for testing purposes

    void UploadDataQueued();
    void UploadDataMapped();
    
private:

	void CreateDescriptorPool();
	void CreateDescriptorSetLayout();
	void CreateDescriptorSets();

	void CreatePipeline();
	void CompileShaders();
	void CreateCommmandBuffers();

	void AllocateResources();

	void UploadData();
  

	ArrakisComputeObjectVulkan() = delete;
	ArrakisComputeObjectVulkan(const ArrakisComputeObjectVulkan& aComputeObject) = delete;
	ArrakisComputeObjectVulkan& operator=(const ArrakisComputeObjectVulkan&) = delete;

	ArrakisRenderInfo::tPtr mRenderInfo;
	ArrakisRenderContextVulkan::tPtr mRenderContext;

	
	VkDescriptorPool mDescriptorPool;
	VkDescriptorSetLayout mDescriptorSetLayout;

    VkCommandPool mTransferCmdPool;
    VkCommandBuffer mTransferBuffer;

	VkCommandPool mCommandPool;
	VkCommandBuffer mCmdBuffer;

	VkPipeline mPipeline; //only one for now 
	ComputeData mComputeData; //for now its fine	

	VkPipelineShaderStageCreateInfo mShaderStageCreateInfo = {}; 
	ArrakisComputePrimitiveVulkan mPrimitive;
};
