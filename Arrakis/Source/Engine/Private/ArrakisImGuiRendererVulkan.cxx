#include "ArrakisImGuiRendererVulkan.h"
#include "ArrakisShaderManagerVulkan.h"

#include <array>


#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

ArrakisImGuiRendererVulkan::ArrakisImGuiRendererVulkan(ArrakisRenderContextVulkan::tPtr& aRenderContext) :
	mRenderContext(aRenderContext)
{

}

void ArrakisImGuiRendererVulkan::Init()
{
	//dont forget to connect ImGUI with windows HWMD 
	// Set some basic ImGui info
	ImGuiIO& vIO = ImGui::GetIO();
	vIO.RenderDrawListsFn = Render;
	vIO.UserData = mRenderContext.get(); //pass the necessary data

	InitDescriptorSetLayout();
	InitDescriptorSetPool();	
	InitPipelineLayout();	
	InitRenderPass();

	InitPipeline();
	InitImage();
	
	InitSampler();
	UploadData();

	InitImGui();

	CreateCommandBuffer();
	CreateFences();
}


void ArrakisImGuiRendererVulkan::InitPipeline()
{
	VkResult U_ASSERT_ONLY vResult;
	//set bit flag for it
	//create pipeline for gui rendering		
	std::array< VkPipelineShaderStageCreateInfo, 2 > vShaderStages;

	ArrakisShaderManagerVulkan vArrakisShaderManager;

	std::string vVertShaderSourceDst = "D:/Arrakis/Arrakis/Shaders/imgui.vert";
	vArrakisShaderManager.Compile(vVertShaderSourceDst, vShaderStages[0], mRenderContext->mDevice);

	std::string vFragShaderSourceDst = "D:/Arrakis/Arrakis/Shaders/imgui.frag";
	vArrakisShaderManager.Compile(vFragShaderSourceDst, vShaderStages[1], mRenderContext->mDevice);

	VkVertexInputBindingDescription vVertexInputBinding = {};
	vVertexInputBinding.binding = 0;
	vVertexInputBinding.stride = sizeof(ImDrawVert);
	vVertexInputBinding.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

	std::array<VkVertexInputAttributeDescription, 3 > vVertexInputAttributeDescriptions = {};

	vVertexInputAttributeDescriptions[0].location = 0;
	vVertexInputAttributeDescriptions[0].format = VK_FORMAT_R32G32_SFLOAT;
	vVertexInputAttributeDescriptions[0].offset = offsetof(ImDrawVert, pos);

	vVertexInputAttributeDescriptions[1].location = 1;
	vVertexInputAttributeDescriptions[1].format = VK_FORMAT_R32G32_SFLOAT;
	vVertexInputAttributeDescriptions[1].offset = offsetof(ImDrawVert, uv);

	vVertexInputAttributeDescriptions[2].location = 2;
	vVertexInputAttributeDescriptions[2].format = VK_FORMAT_R8G8B8A8_UNORM;
	vVertexInputAttributeDescriptions[2].offset = offsetof(ImDrawVert, col);

	// Create a rendering pipeline
	// Vertex input info
	VkPipelineVertexInputStateCreateInfo vVertexInputInfo = {};
	vVertexInputInfo.pNext = nullptr;
	vVertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
	vVertexInputInfo.vertexAttributeDescriptionCount = 3;
	vVertexInputInfo.pVertexAttributeDescriptions = vVertexInputAttributeDescriptions.data();
	vVertexInputInfo.vertexBindingDescriptionCount = 1;
	vVertexInputInfo.pVertexBindingDescriptions = &vVertexInputBinding;

	// Vertex input assembly
	VkPipelineInputAssemblyStateCreateInfo vInputAssemblyInfo = {};
	vInputAssemblyInfo.pNext = nullptr;
	vInputAssemblyInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
	vInputAssemblyInfo.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;

	// Viewport info
	VkPipelineViewportStateCreateInfo vViewPortInfo = {};
	vViewPortInfo.pNext = nullptr;
	vViewPortInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
	vViewPortInfo.viewportCount = 1;
	vViewPortInfo.scissorCount = 1;

	// Rasterization info
	VkPipelineRasterizationStateCreateInfo vRasterisationInfo = {};
	vRasterisationInfo.pNext = nullptr;
	vRasterisationInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
	vRasterisationInfo.polygonMode = VK_POLYGON_MODE_FILL;
	vRasterisationInfo.cullMode = VK_CULL_MODE_NONE;
	vRasterisationInfo.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
	vRasterisationInfo.depthClampEnable = VK_FALSE;
	vRasterisationInfo.rasterizerDiscardEnable = VK_FALSE;
	vRasterisationInfo.depthBiasEnable = VK_FALSE;

	// Multisampling info
	VkPipelineMultisampleStateCreateInfo vMultiSampleInfo = {};
	vMultiSampleInfo.pNext = nullptr;
	vMultiSampleInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
	vMultiSampleInfo.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;

	// Depth stencil info
	VkPipelineDepthStencilStateCreateInfo vDepthStencilInfo = {};
	vDepthStencilInfo.pNext = nullptr;
	vDepthStencilInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
	vDepthStencilInfo.depthTestEnable = VK_TRUE;
	vDepthStencilInfo.depthWriteEnable = VK_TRUE;
	vDepthStencilInfo.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
	vDepthStencilInfo.depthBoundsTestEnable = VK_FALSE;
	vDepthStencilInfo.back.failOp = VK_STENCIL_OP_KEEP;
	vDepthStencilInfo.back.passOp = VK_STENCIL_OP_KEEP;
	vDepthStencilInfo.back.compareOp = VK_COMPARE_OP_ALWAYS;
	vDepthStencilInfo.stencilTestEnable = VK_FALSE;
	vDepthStencilInfo.front = vDepthStencilInfo.back;

	// Color blending info
	VkPipelineColorBlendAttachmentState vColorBlendAttachment = {};
	vColorBlendAttachment.blendEnable = VK_TRUE;
	vColorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
	vColorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
	vColorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;
	vColorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
	vColorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
	vColorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
	vColorBlendAttachment.colorWriteMask = 0xF;

	VkPipelineColorBlendStateCreateInfo vColorBlendInfo = {};
	vColorBlendInfo.pNext = nullptr;
	vColorBlendInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	vColorBlendInfo.attachmentCount = 1;
	vColorBlendInfo.pAttachments = &vColorBlendAttachment;

	// Dynamic states
	std::vector<VkDynamicState> vDynamicStates =
	{
		VK_DYNAMIC_STATE_VIEWPORT,
		VK_DYNAMIC_STATE_SCISSOR
	};

	VkPipelineDynamicStateCreateInfo vDynamicInfo = {};
	vDynamicInfo.pNext = nullptr;
	vDynamicInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
	vDynamicInfo.dynamicStateCount = static_cast<uint32_t>(vDynamicStates.size());
	vDynamicInfo.pDynamicStates = vDynamicStates.data();

	// Create the pipeline cache
	VkPipelineCacheCreateInfo vPipelineCacheInfo = {};
	vPipelineCacheInfo.pNext = nullptr;
	vPipelineCacheInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO;

	vResult = vkCreatePipelineCache(mRenderContext->mDevice, &vPipelineCacheInfo, nullptr, &mRenderContext->mGuiPipelineCache);//beware
	assert(vResult == VK_SUCCESS);

	VkGraphicsPipelineCreateInfo vPipelineInfo = {};
	vPipelineInfo.pNext = nullptr;
	vPipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
	vPipelineInfo.stageCount = 2;
	vPipelineInfo.pStages = vShaderStages.data();
	vPipelineInfo.pVertexInputState = &vVertexInputInfo;
	vPipelineInfo.pInputAssemblyState = &vInputAssemblyInfo;
	vPipelineInfo.pViewportState = &vViewPortInfo;
	vPipelineInfo.pRasterizationState = &vRasterisationInfo;
	vPipelineInfo.pMultisampleState = &vMultiSampleInfo;
	vPipelineInfo.pDepthStencilState = &vDepthStencilInfo;
	vPipelineInfo.pColorBlendState = &vColorBlendInfo;
	vPipelineInfo.pDynamicState = &vDynamicInfo;
	vPipelineInfo.renderPass = mRenderContext->mGuiRenderPass;
	vPipelineInfo.layout = mRenderContext->mGuiPipelineLayout;

	vResult = vkCreateGraphicsPipelines(mRenderContext->mDevice, mRenderContext->mGuiPipelineCache, 1, &vPipelineInfo, nullptr, &mRenderContext->mGuiPipeline);
	assert(vResult == VK_SUCCESS);
}

void ArrakisImGuiRendererVulkan::InitPipelineLayout()
{
	VkResult U_ASSERT_ONLY vResult;

	VkPushConstantRange vPushConstantRange = {};

	vPushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
	vPushConstantRange.size = sizeof(float) * 16;

	VkPipelineLayoutCreateInfo vPipelineLayoutInfo = {};
	vPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	vPipelineLayoutInfo.setLayoutCount = 1;
	vPipelineLayoutInfo.pSetLayouts = &mRenderContext->mGuiDescSetLayout;
	vPipelineLayoutInfo.pushConstantRangeCount = 1;
	vPipelineLayoutInfo.pPushConstantRanges = &vPushConstantRange;

	vResult = vkCreatePipelineLayout(mRenderContext->mDevice, &vPipelineLayoutInfo, nullptr, &mRenderContext->mGuiPipelineLayout);
	assert(vResult == VK_SUCCESS);
}

void ArrakisImGuiRendererVulkan::InitDescriptorSetPool()
{
	VkResult U_ASSERT_ONLY vResult;
	
	VkDescriptorPoolSize vDescriptorPoolSize = {};
	vDescriptorPoolSize.type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	vDescriptorPoolSize.descriptorCount = 1;

	VkDescriptorPoolCreateInfo vDescriptorPoolInfo = {};
	vDescriptorPoolInfo.pNext = nullptr;
	vDescriptorPoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	vDescriptorPoolInfo.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
	vDescriptorPoolInfo.poolSizeCount = 1;
	vDescriptorPoolInfo.pPoolSizes = &vDescriptorPoolSize;
	vDescriptorPoolInfo.maxSets = 1;

	vResult = vkCreateDescriptorPool(mRenderContext->mDevice, &vDescriptorPoolInfo, nullptr, &mDescriptorPool);
	assert(vResult == VK_SUCCESS);

	// Setup up the descriptor set
	VkDescriptorSetAllocateInfo vDescriptorSetInfo = {};
	vDescriptorSetInfo.pNext = nullptr;
	vDescriptorSetInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	vDescriptorSetInfo.descriptorPool = mDescriptorPool;
	vDescriptorSetInfo.descriptorSetCount = 1;
	vDescriptorSetInfo.pSetLayouts = &mRenderContext->mGuiDescSetLayout;

	vResult = vkAllocateDescriptorSets(mRenderContext->mDevice, &vDescriptorSetInfo, &mRenderContext->mGuiDescSet);
	assert(vResult == VK_SUCCESS);
}


void ArrakisImGuiRendererVulkan::InitDescriptorSetLayout()
{
	VkResult U_ASSERT_ONLY vResult;

	VkDescriptorSetLayoutBinding vLayoutBindings = {};

	vLayoutBindings.binding = 0;
	vLayoutBindings.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	vLayoutBindings.descriptorCount = 1;
	vLayoutBindings.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

	VkDescriptorSetLayoutCreateInfo vLayoutInfo = {};

	vLayoutInfo.pNext = nullptr;
	vLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
	vLayoutInfo.bindingCount = 1;
	vLayoutInfo.pBindings = &vLayoutBindings;

	vResult = vkCreateDescriptorSetLayout(mRenderContext->mDevice, &vLayoutInfo, nullptr, &mRenderContext->mGuiDescSetLayout);
	assert(vResult == VK_SUCCESS);
}

void ArrakisImGuiRendererVulkan::InitRenderPass()
{
	VkResult U_ASSERT_ONLY vResult;

	VkAttachmentDescription vAttachmentDescription = {};
	vAttachmentDescription.format = mRenderContext->mFormat;
	vAttachmentDescription.samples = VK_SAMPLE_COUNT_1_BIT;
	vAttachmentDescription.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD; //VK_ATTACHMENT_LOAD_OP_LOAD
	vAttachmentDescription.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
	vAttachmentDescription.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
	vAttachmentDescription.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	vAttachmentDescription.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	vAttachmentDescription.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

	VkAttachmentReference vAttachmentReference = {};
	vAttachmentReference.attachment = 0;
	vAttachmentReference.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;


	VkAttachmentDescription vDepthAttachment = {};
	vDepthAttachment.format = mRenderContext->FindDepthFormat();
	vDepthAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
	vDepthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
	vDepthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	vDepthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
	vDepthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
	vDepthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
	vDepthAttachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

	VkAttachmentReference vDepthAttachmentRef = {};
	vDepthAttachmentRef.attachment = 1;
	vDepthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;



	VkSubpassDescription vSubPassDescription = {};
	vSubPassDescription.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
	vSubPassDescription.colorAttachmentCount = 1;
	vSubPassDescription.pColorAttachments = &vAttachmentReference;
	vSubPassDescription.pDepthStencilAttachment = &vDepthAttachmentRef;

	std::array<VkAttachmentDescription, 2> vAttachments = {vAttachmentDescription, vDepthAttachment};

	VkRenderPassCreateInfo vRenderPassInfo = {};
	vRenderPassInfo.pNext = nullptr;
	vRenderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
	vRenderPassInfo.subpassCount = 1;
	vRenderPassInfo.pSubpasses = &vSubPassDescription;
	vRenderPassInfo.attachmentCount = vAttachments.size();
	vRenderPassInfo.pAttachments = vAttachments.data();


	vResult = vkCreateRenderPass(mRenderContext->mDevice, &vRenderPassInfo, nullptr, &mRenderContext->mGuiRenderPass);
	assert(vResult == VK_SUCCESS);
}

void ArrakisImGuiRendererVulkan::InitImage()
{
	VkResult U_ASSERT_ONLY vResult;

	ImGuiIO vIO = ImGui::GetIO();
	uint8_t* vPixels;
	int32_t vWidth, vHeight;

	vIO.Fonts->GetTexDataAsRGBA32(&vPixels, &vWidth, &vHeight);

	// Prepare font texture
	VkImageCreateInfo vImageInfo = {};
	vImageInfo.pNext = nullptr;
	vImageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
	vImageInfo.imageType = VK_IMAGE_TYPE_2D;
	vImageInfo.format = VK_FORMAT_R8G8B8A8_UNORM;
	vImageInfo.extent = { static_cast<uint32_t>(vWidth), static_cast<uint32_t>(vHeight), 1 };
	vImageInfo.mipLevels = 1;
	vImageInfo.arrayLayers = 1;
	vImageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
	vImageInfo.tiling = VK_IMAGE_TILING_LINEAR;
	vImageInfo.usage = VK_IMAGE_USAGE_SAMPLED_BIT;
	vImageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
	vImageInfo.initialLayout = VK_IMAGE_LAYOUT_PREINITIALIZED;// VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;//VK_IMAGE_LAYOUT_UNDEFINED;

	vResult = vkCreateImage(mRenderContext->mDevice, &vImageInfo, nullptr, &mFontImage);
	assert(vResult == VK_SUCCESS);

	AllocateImageMemory();
}

void ArrakisImGuiRendererVulkan::AllocateImageMemory()
{
	VkResult U_ASSERT_ONLY vResult;

	VkMemoryRequirements vMemoryRequirements = {};
	vkGetImageMemoryRequirements(mRenderContext->mDevice, mFontImage, &vMemoryRequirements);

	VkMemoryAllocateInfo vMemoryAllocationInfo = {};
	vMemoryAllocationInfo.pNext = nullptr;
	vMemoryAllocationInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	vMemoryAllocationInfo.allocationSize = vMemoryRequirements.size;

	VkBool32 vMemResult = mRenderContext->GetMemoryType(vMemoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT, &vMemoryAllocationInfo.memoryTypeIndex);
	assert(vMemResult == VK_TRUE);

	vResult = vkAllocateMemory(mRenderContext->mDevice, &vMemoryAllocationInfo, nullptr, &mFontMemory);//SURE, check it later
	assert(vResult == VK_SUCCESS);

	vResult = vkBindImageMemory(mRenderContext->mDevice, mFontImage, mFontMemory, 0);
	assert(vResult == VK_SUCCESS);

	VkImageViewCreateInfo vImageViewInfo = {}; 
	vImageViewInfo.pNext = nullptr;
	vImageViewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	vImageViewInfo.image = mFontImage;
	vImageViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
	vImageViewInfo.format = VK_FORMAT_R8G8B8A8_UNORM;
	vImageViewInfo.components = { VK_COMPONENT_SWIZZLE_R, VK_COMPONENT_SWIZZLE_G, VK_COMPONENT_SWIZZLE_B, VK_COMPONENT_SWIZZLE_A };
	vImageViewInfo.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

	vResult = vkCreateImageView(mRenderContext->mDevice, &vImageViewInfo, nullptr, &mFontImageView);
	assert(vResult == VK_SUCCESS);
}

void ArrakisImGuiRendererVulkan::InitSampler()
{
	VkResult U_ASSERT_ONLY vResult;

	VkSamplerCreateInfo vSamplerInfo = {};
	vSamplerInfo.pNext = nullptr;
	vSamplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	vSamplerInfo.magFilter = VK_FILTER_NEAREST;
	vSamplerInfo.minFilter = VK_FILTER_NEAREST;
	vSamplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
	vSamplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	vSamplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	vSamplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
	vSamplerInfo.anisotropyEnable = VK_FALSE;
	vSamplerInfo.maxAnisotropy = 1.0f;
	vSamplerInfo.compareEnable = VK_TRUE;
	vSamplerInfo.compareOp = VK_COMPARE_OP_NEVER;
	vSamplerInfo.borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE;
	vSamplerInfo.unnormalizedCoordinates = VK_FALSE;

	vResult = vkCreateSampler(mRenderContext->mDevice, &vSamplerInfo, nullptr, &mFontSampler);
	assert(vResult == VK_SUCCESS);

	// Update descriptors
	VkDescriptorImageInfo vDescriptorImageInfo = {};
	vDescriptorImageInfo.imageLayout = VK_IMAGE_LAYOUT_GENERAL;
	vDescriptorImageInfo.sampler = mFontSampler;
	vDescriptorImageInfo.imageView = mFontImageView;

	VkWriteDescriptorSet vWriteDescriptorSet = {};
	vWriteDescriptorSet.pNext = nullptr;
	vWriteDescriptorSet.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	vWriteDescriptorSet.dstSet = mRenderContext->mGuiDescSet;
	vWriteDescriptorSet.descriptorCount = 1;
	vWriteDescriptorSet.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	vWriteDescriptorSet.pImageInfo = &vDescriptorImageInfo;

	vkUpdateDescriptorSets(mRenderContext->mDevice, 1, &vWriteDescriptorSet, 0, nullptr);	
}

void ArrakisImGuiRendererVulkan::UploadData()
{
	VkResult U_ASSERT_ONLY vResult;

	const ImGuiIO& vIO = ImGui::GetIO();

	uint8_t* vPixels;
	int32_t vWidth, vHeight;
	vIO.Fonts->GetTexDataAsRGBA32(&vPixels, &vWidth, &vHeight);

	VkImageSubresource vImageSubResource = {};
	vImageSubResource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;

	VkSubresourceLayout vSubResourceLayout = {};
	vkGetImageSubresourceLayout(mRenderContext->mDevice, mFontImage, &vImageSubResource, &vSubResourceLayout);

	void* vData = nullptr;

	vResult = vkMapMemory(mRenderContext->mDevice, mFontMemory, 0, vSubResourceLayout.size, 0, &vData);
	assert(vResult == VK_SUCCESS);

	memcpy(vData, vPixels, vSubResourceLayout.size);

	vkUnmapMemory(mRenderContext->mDevice, mFontMemory);
}

void ArrakisImGuiRendererVulkan::CreateCommandBuffer()
{
	VkResult U_ASSERT_ONLY vResult;

	VkCommandPoolCreateInfo vCommandPoolInfo = {};
	vCommandPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	vCommandPoolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
	vCommandPoolInfo.queueFamilyIndex = mRenderContext->mPresentQueueFamily;

	vResult = vkCreateCommandPool(mRenderContext->mDevice, &vCommandPoolInfo, nullptr, &mCommandPool);
	assert(vResult == VK_SUCCESS);

	VkCommandBufferAllocateInfo vCmdInfo = {};
	vCmdInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	vCmdInfo.commandBufferCount = 1;
	vCmdInfo.commandPool = mCommandPool;

	vResult = vkAllocateCommandBuffers(mRenderContext->mDevice, &vCmdInfo, &mRenderContext->mGuiCommandBuffer);
	assert(vResult == VK_SUCCESS);
}

void ArrakisImGuiRendererVulkan::CreateFences()
{
	VkResult U_ASSERT_ONLY vResult;

	VkFenceCreateInfo vFenceInfo = {};
	vFenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	vFenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

	vResult = vkCreateFence(mRenderContext->mDevice, &vFenceInfo, nullptr, &mRenderContext->mGuiFence);
	assert(vResult == VK_SUCCESS);	
}


void ArrakisImGuiRendererVulkan::Render(ImDrawData* aDrawData)
{	
	VkResult U_ASSERT_ONLY vResult;

	ArrakisRenderContextVulkan& vRenderer = *(ArrakisRenderContextVulkan*)ImGui::GetIO().UserData;

	ImGuiIO& vIO = ImGui::GetIO();

	uint32_t width = static_cast<uint32_t>(vIO.DisplaySize.x);
	uint32_t height = static_cast<uint32_t>(vIO.DisplaySize.y);
	aDrawData->ScaleClipRects(vIO.DisplayFramebufferScale);

	vResult = vkWaitForFences(vRenderer.mDevice, 1, &vRenderer.mGuiFence, true, UINT64_MAX);
	assert(vResult == VK_SUCCESS);

	vResult = vkResetFences(vRenderer.mDevice, 1, &vRenderer.mGuiFence);
	assert(vResult == VK_SUCCESS);

	VkCommandBufferResetFlagBits vCmdbufferResetFlags = VK_COMMAND_BUFFER_RESET_RELEASE_RESOURCES_BIT;
	vResult = vkResetCommandBuffer(vRenderer.mGuiCommandBuffer, vCmdbufferResetFlags);
	assert(vResult == VK_SUCCESS);

	for (const auto& buffer : vRenderer.mVertexBuffers) //TODO: ugly fix me, megatexturing
	{
		vkDestroyBuffer(vRenderer.mDevice, buffer, nullptr);
	}

	for (const auto& memory : vRenderer.mBufferMemories) //TODO: ugly fix me, megatexturing
	{
		vkFreeMemory(vRenderer.mDevice, memory, nullptr);
	}

	const ArrakisBackbuffer& vBackbuffer = vRenderer.mAcquiredBackbuffer;
	const uint32_t vFrameIndex = vBackbuffer.mImageIndex;

	VkCommandBufferBeginInfo vBeginInfo = {};
	vBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	vBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT; //primary cmd and multiple use
		
	vResult = vkBeginCommandBuffer(vRenderer.mGuiCommandBuffer, &vBeginInfo);
	assert(vResult == VK_SUCCESS);

	//VkClearColorValue vColorValue = { 2.0f, 2.0f, 2.0f, 0.0f };

	//VkClearValue vClearValue;
	//vClearValue.color = vColorValue; //parameterize me later

	VkRenderPassBeginInfo vRenderPassBeginInfo = {};
	vRenderPassBeginInfo.pNext = nullptr;
	vRenderPassBeginInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
	vRenderPassBeginInfo.framebuffer = vRenderer.mFramebuffers[vFrameIndex];
	vRenderPassBeginInfo.renderPass = vRenderer.mGuiRenderPass;
	vRenderPassBeginInfo.renderArea.offset.x = 0;
	vRenderPassBeginInfo.renderArea.offset.y = 0;
	vRenderPassBeginInfo.renderArea.extent.width = width;
	vRenderPassBeginInfo.renderArea.extent.height = height;
	vRenderPassBeginInfo.clearValueCount = vRenderer.mRenderPassClearValues.size();
    vRenderPassBeginInfo.pClearValues = vRenderer.mRenderPassClearValues.data();

	vkCmdBeginRenderPass(vRenderer.mGuiCommandBuffer, &vRenderPassBeginInfo, VK_SUBPASS_CONTENTS_INLINE);

	VkViewport vViewPort = {};
	vViewPort.width = vIO.DisplaySize.x;
	vViewPort.height = vIO.DisplaySize.y;
	vViewPort.minDepth = 0.0f;
	vViewPort.maxDepth = 1.0f;

	vkCmdSetViewport(vRenderer.mGuiCommandBuffer, 0, 1, &vViewPort);

	vkCmdBindDescriptorSets(vRenderer.mGuiCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, vRenderer.mGuiPipelineLayout, 0, 1, &vRenderer.mGuiDescSet, 0, nullptr);

	float vScale[2];
    vScale[0] = 2.0f/vIO.DisplaySize.x;
    vScale[1] = 2.0f/vIO.DisplaySize.y;

    float vTranslate[2];
    vTranslate[0] = -1.0f;
    vTranslate[1] = -1.0f;

    vkCmdPushConstants(vRenderer.mGuiCommandBuffer, vRenderer.mGuiPipelineLayout, VK_SHADER_STAGE_VERTEX_BIT, sizeof(float) * 0, sizeof(float) * 2, vScale);
    vkCmdPushConstants(vRenderer.mGuiCommandBuffer, vRenderer.mGuiPipelineLayout, VK_SHADER_STAGE_VERTEX_BIT, sizeof(float) * 2, sizeof(float) * 2, vTranslate);
	vkCmdBindPipeline(vRenderer.mGuiCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, vRenderer.mGuiPipeline);

	std::vector<VkBuffer>& vRenderBuffer = vRenderer.mVertexBuffers;
	std::vector<VkDeviceMemory>& vBufferMemory = vRenderer.mBufferMemories;

	vRenderBuffer.resize(aDrawData->CmdListsCount);
	vBufferMemory.resize(aDrawData->CmdListsCount);

	for (int32_t i = 0; i < aDrawData->CmdListsCount; i++)
	{
		ImDrawList* draw_list = aDrawData->CmdLists[i];

		VkBufferCreateInfo vRenderBufferInfo = {};
		vRenderBufferInfo.pNext = nullptr;
		vRenderBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
		vRenderBufferInfo.size = draw_list->IdxBuffer.size() * sizeof(ImDrawIdx) + draw_list->VtxBuffer.size() * sizeof(ImDrawVert);
		vRenderBufferInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT;

		vResult = vkCreateBuffer(vRenderer.mDevice, &vRenderBufferInfo, nullptr, &vRenderBuffer[i]);
		assert(vResult == VK_SUCCESS);

		VkMemoryRequirements vBufferMemoryRequirements;
		vkGetBufferMemoryRequirements(vRenderer.mDevice, vRenderBuffer[i], &vBufferMemoryRequirements);

		VkMemoryAllocateInfo vMemoryAllocationInfo = {};
		vMemoryAllocationInfo.pNext = nullptr;
		vMemoryAllocationInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
		vMemoryAllocationInfo.allocationSize = vBufferMemoryRequirements.size;

		vRenderer.GetMemoryType(vBufferMemoryRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT, &vMemoryAllocationInfo.memoryTypeIndex);
		vResult = vkAllocateMemory(vRenderer.mDevice, &vMemoryAllocationInfo, nullptr, &vBufferMemory[i]);
		assert(vResult == VK_SUCCESS);

		void* vData;

		vResult = vkMapMemory(vRenderer.mDevice, vBufferMemory[i], 0, vMemoryAllocationInfo.allocationSize, 0, &vData);
		assert(vResult == VK_SUCCESS);

		memcpy(vData, &draw_list->VtxBuffer.front(), draw_list->VtxBuffer.size() * sizeof(ImDrawVert));
		memcpy(static_cast<uint8_t*>(vData) + draw_list->VtxBuffer.size() * sizeof(ImDrawVert), &draw_list->IdxBuffer.front(), draw_list->IdxBuffer.size() * sizeof(ImDrawIdx));//change cast

		vkUnmapMemory(vRenderer.mDevice, vBufferMemory[i]);

		vResult = vkBindBufferMemory(vRenderer.mDevice, vRenderBuffer[i], vBufferMemory[i], 0);
		assert(vResult == VK_SUCCESS);

		uint64_t vOffset = 0;
		vkCmdBindVertexBuffers(vRenderer.mGuiCommandBuffer, 0, 1, &vRenderBuffer[i], &vOffset);
		vkCmdBindIndexBuffer(vRenderer.mGuiCommandBuffer, vRenderBuffer[i], draw_list->VtxBuffer.size() * sizeof(ImDrawVert), VK_INDEX_TYPE_UINT16);

		uint32_t index_offset = 0;

		for (int32_t j = 0; j < draw_list->CmdBuffer.size(); j++)
		{
			ImDrawCmd* draw_cmd = &draw_list->CmdBuffer[j];

			if (draw_cmd->UserCallback)
			{
				draw_cmd->UserCallback(draw_list, draw_cmd);
			}
			else
			{
				VkRect2D scissor;
				scissor.offset.x = static_cast<int32_t>(draw_cmd->ClipRect.x);
				scissor.offset.y = static_cast<int32_t>(draw_cmd->ClipRect.y);
				scissor.extent.width = static_cast<int32_t>(draw_cmd->ClipRect.z - draw_cmd->ClipRect.x);
				scissor.extent.height = static_cast<int32_t>(draw_cmd->ClipRect.w - draw_cmd->ClipRect.y);

				vkCmdSetScissor(vRenderer.mGuiCommandBuffer, 0, 1, &scissor);
				vkCmdDrawIndexed(vRenderer.mGuiCommandBuffer, draw_cmd->ElemCount, 1, index_offset, 0, 0);
			}

			index_offset += draw_cmd->ElemCount;
		}
	}

	vkCmdEndRenderPass(vRenderer.mGuiCommandBuffer);	
	vResult = vkEndCommandBuffer(vRenderer.mGuiCommandBuffer);
	assert(vResult == VK_SUCCESS);

	VkSubmitInfo vSubmitInfo = {};
	vSubmitInfo.pNext = nullptr;
	vSubmitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
	vSubmitInfo.waitSemaphoreCount = 1;	
	vSubmitInfo.pWaitSemaphores = &vBackbuffer.mRenderSemaphore; //wait on rendering semaphore
	vSubmitInfo.signalSemaphoreCount = 1;
	vSubmitInfo.pSignalSemaphores = &vBackbuffer.mGuiRenderSemaphore;
	vSubmitInfo.commandBufferCount = 1;
	vSubmitInfo.pCommandBuffers = &vRenderer.mGuiCommandBuffer;

	VkPipelineStageFlags vWaitDstStages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT; //wait stage inherited from RenderObject
	vSubmitInfo.pWaitDstStageMask = &vWaitDstStages;

 	vResult = vkQueueSubmit(vRenderer.mPresentQueue, 1, &vSubmitInfo, vRenderer.mGuiFence); //set up Semaphores!!! and fix push constant so do bindings
	assert(vResult == VK_SUCCESS);
}

void ArrakisImGuiRendererVulkan::InitImGui()
{
	ImGuiIO& io = ImGui::GetIO();
	io.DisplaySize.x = static_cast<float>(512);
	io.DisplaySize.y = static_cast<float>(512);
}