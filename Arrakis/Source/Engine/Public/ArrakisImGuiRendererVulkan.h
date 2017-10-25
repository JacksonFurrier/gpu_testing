#pragma once
#include <memory>
#include <array>
#include <imGui/imgui.h>

#include "ArrakisRenderContextVulkan.h"


class ArrakisImGuiRendererVulkan
{
public:

	using tPtr = std::shared_ptr<ArrakisImGuiRendererVulkan>;
	using tConstPtr = std::shared_ptr<const ArrakisImGuiRendererVulkan>;

	using tContextPtr = std::shared_ptr<ArrakisRenderContextVulkan>;
	using tConstContextPtr = std::shared_ptr<const ArrakisRenderContextVulkan>;
		
	ArrakisImGuiRendererVulkan(ArrakisRenderContextVulkan::tPtr& aRenderContext);

	static void Render(ImDrawData* aDrawData);

	void Init();

private:
	void InitPipeline();
	void InitPipelineLayout();
	void InitDescriptorSetPool();
	void InitDescriptorSetLayout();
	void InitRenderPass();

	void InitImage();
	void AllocateImageMemory();

	void InitSampler();
	void UploadData();

	void CreateCommandBuffer();
	void CreateFences();

	void InitImGui();

	

	tContextPtr mRenderContext;	
	VkRenderPass mRenderPass;
	VkDescriptorPool mDescriptorPool;
	
	VkImage mFontImage;
	VkImageView mFontImageView;
	VkDeviceMemory mFontMemory;
	VkSampler mFontSampler;

	VkCommandPool mCommandPool;	

	VkImage mFakeImage;
	VkImageView mImageView;
};