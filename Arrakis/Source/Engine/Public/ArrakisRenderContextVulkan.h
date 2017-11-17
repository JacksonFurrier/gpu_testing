#pragma once

#include <memory>
#include <queue>
#include <vector>

#include <vulkan/vulkan.h>

#include "ArrakisRenderContext.h"
#include "ArrakisBackBuffer.h"

class ArrakisRenderContextVulkan : public ArrakisRenderContext{
public:
    typedef std::shared_ptr<ArrakisRenderContextVulkan> tPtr;
    typedef std::shared_ptr<const ArrakisRenderContextVulkan> tConstPtr;

    explicit ArrakisRenderContextVulkan()
        : ArrakisRenderContext(), mDevice(nullptr), mPresentQueue(nullptr), mComputeQueue(nullptr),
		mPresentQueueFamily(0), mGPUProperties(), mExtent(), mMemoryFlags(), mRenderPass(nullptr),
		mViewPort(), mScissors(), mSwapchain(), mBackbuffers(), mFormat(), mComputeDescSetLayout(),
		mFramebuffers(), mGuiPipeline(), mGuiDescSetLayout()
    {
        mRenderPassClearValues.resize(2);
    	mRenderPassClearValues[0].color = { 0.0f, 0.1f, 0.2f, 1.0f };
    	mRenderPassClearValues[1].depthStencil = {1.0f, 0};
    }
    
	uint32_t mComputeQueueFamily;
    uint32_t mTransferQueueFamily;
	uint32_t mGraphicsQueueFamily;
	VkQueue mComputeQueue;
    VkQueue mTransferQueue;
	VkQueue mGraphicsQueue;

	VkDescriptorSetLayout mComputeDescSetLayout;
	VkDescriptorSet mComputeDescriptorSet;
	VkPipelineLayout mComputePipelineLayout;

	uint32_t mPresentQueueFamily;
    VkQueue mPresentQueue;

	VkDevice mDevice;
	VkPhysicalDevice mPhysicalDevice;

    VkSwapchainKHR mSwapchain;
    VkExtent2D mExtent;

	std::vector<VkClearValue> mRenderPassClearValues;


    VkPhysicalDeviceProperties mGPUProperties;
    std::vector<VkMemoryPropertyFlags> mMemoryFlags;

    VkRenderPass mRenderPass;
	VkRenderPass mGuiRenderPass;

    VkViewport mViewPort;
    VkRect2D mScissors;

    VkPipeline mPipeline;
    VkPipelineLayout mPipelineLayout;

	VkPipeline mGuiPipeline;
	VkPipelineLayout mGuiPipelineLayout;
	VkPipelineCache mGuiPipelineCache;
	VkCommandBuffer mGuiCommandBuffer;
	
    std::queue<ArrakisBackbuffer> mBackbuffers;
    ArrakisBackbuffer mAcquiredBackbuffer;

    VkDescriptorSetLayout mDescSetLayout;
	VkDescriptorSetLayout mGuiDescSetLayout;
	VkDescriptorSet mGuiDescSet;

    VkFormat mFormat;

	VkCommandPool mCommandPool = VK_NULL_HANDLE;

	VkFramebuffer mGuiFramebuffer;
	VkFence mGuiFence;

	std::vector<VkFramebuffer> mFramebuffers;


	std::vector<VkBuffer> mVertexBuffers;
	std::vector<VkDeviceMemory> mBufferMemories;

	VkBool32 GetMemoryType(uint32_t aTypeBits, VkFlags aProps, uint32_t* aTypeIndex)
	{
		for (uint8_t i = 0; i < 32; i++)
		{
			if ((aTypeBits & 1) == 1)
			{
				if ((mMemoryFlags[i] & aProps) == aProps)
				{
					*aTypeIndex = i;
					return true;
				}
			}

			aTypeBits >>= 1;
		}

		return false;
	}

	VkFormat FindSupportedFormat(const std::vector<VkFormat>& aCandidates, VkImageTiling aTiling, VkFormatFeatureFlags aFeatures) {
        for (VkFormat vFormat : aCandidates) {
            VkFormatProperties vProps;
            vkGetPhysicalDeviceFormatProperties(mPhysicalDevice, vFormat, &vProps);
            if (aTiling == VK_IMAGE_TILING_LINEAR && (vProps.linearTilingFeatures & aFeatures) == aFeatures) {
                return vFormat;
            }
            else if (aTiling == VK_IMAGE_TILING_OPTIMAL && (vProps.optimalTilingFeatures & aFeatures) == aFeatures) {
                return vFormat;
            }
        }
        assert(false);
    }

    VkFormat FindDepthFormat() {
        return FindSupportedFormat(
            {VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT},
            VK_IMAGE_TILING_OPTIMAL,
            VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT
        );
    }

	uint32_t FindMemoryType(uint32_t aTypeFilter, VkMemoryPropertyFlags aProperties) {
        VkPhysicalDeviceMemoryProperties vMemProperties;
        vkGetPhysicalDeviceMemoryProperties(mPhysicalDevice, &vMemProperties);

        for (uint32_t i = 0; i < vMemProperties.memoryTypeCount; i++) {
            if ((aTypeFilter & (1 << i)) && (vMemProperties.memoryTypes[i].propertyFlags & aProperties) == aProperties) {
                return i;
            }
        }
		assert(false);
    }

	void CreateImage(uint32_t aWidth, uint32_t aHeight, VkFormat aFormat, VkImageTiling aTiling, VkImageUsageFlags aUsage, VkMemoryPropertyFlags aProperties, VkImage& aImage, VkDeviceMemory& aImageMemory) {
        VkResult vResult;

        VkImageCreateInfo vImageInfo = {};
        vImageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        vImageInfo.imageType = VK_IMAGE_TYPE_2D;
        vImageInfo.extent.width = aWidth;
        vImageInfo.extent.height = aHeight;
        vImageInfo.extent.depth = 1;
        vImageInfo.mipLevels = 1;
        vImageInfo.arrayLayers = 1;
        vImageInfo.format = aFormat;
        vImageInfo.tiling = aTiling;
        vImageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        vImageInfo.usage = aUsage;
        vImageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        vImageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        vResult = vkCreateImage(mDevice, &vImageInfo, nullptr, &aImage);
        assert(vResult == VK_SUCCESS);

        VkMemoryRequirements vMemRequirements;
        vkGetImageMemoryRequirements(mDevice, aImage, &vMemRequirements);

        VkMemoryAllocateInfo vAllocInfo = {};
        vAllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        vAllocInfo.allocationSize = vMemRequirements.size;
        vAllocInfo.memoryTypeIndex = FindMemoryType(vMemRequirements.memoryTypeBits, aProperties);

        vResult = vkAllocateMemory(mDevice, &vAllocInfo, nullptr, &aImageMemory);
        assert(vResult == VK_SUCCESS);

        vkBindImageMemory(mDevice, aImage, aImageMemory, 0);
    }

	void CreateImageView(VkImage aImage, VkFormat aFormat, VkImageAspectFlags aAspectFlags, VkImageView &aImageView)
    {
        VkImageViewCreateInfo vViewInfo = {};
        vViewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        vViewInfo.image = aImage;
        vViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        vViewInfo.format = aFormat;
        vViewInfo.subresourceRange.aspectMask = aAspectFlags;
        vViewInfo.subresourceRange.baseMipLevel = 0;
        vViewInfo.subresourceRange.levelCount = 1;
        vViewInfo.subresourceRange.baseArrayLayer = 0;
        vViewInfo.subresourceRange.layerCount = 1;

        VkResult vResult = vkCreateImageView(mDevice, &vViewInfo, nullptr, &aImageView);
        assert(vResult == VK_SUCCESS);
    }

	bool HasStencilComponent(VkFormat aFormat)
    {
        return aFormat == VK_FORMAT_D32_SFLOAT_S8_UINT || aFormat == VK_FORMAT_D24_UNORM_S8_UINT;
    }

	void CreateCommandPool() {
        VkCommandPoolCreateInfo vPoolInfo = {};
        vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        vPoolInfo.queueFamilyIndex = mGraphicsQueueFamily;

        VkResult vResult = vkCreateCommandPool(mDevice, &vPoolInfo, nullptr, &mCommandPool);
		assert(vResult == VK_SUCCESS);
    }

	VkCommandBuffer BeginSingleTimeCommands() {

		if (mCommandPool == VK_NULL_HANDLE) CreateCommandPool();


        VkCommandBufferAllocateInfo vAllocInfo = {};
        vAllocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        vAllocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        vAllocInfo.commandPool = mCommandPool;
        vAllocInfo.commandBufferCount = 1;

        VkCommandBuffer vCommandBuffer;
        vkAllocateCommandBuffers(mDevice, &vAllocInfo, &vCommandBuffer);

        VkCommandBufferBeginInfo vBeginInfo = {};
        vBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        vBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

        vkBeginCommandBuffer(vCommandBuffer, &vBeginInfo);

        return vCommandBuffer;
    }

	void EndSingleTimeCommands(VkCommandBuffer aCommandBuffer) {
        vkEndCommandBuffer(aCommandBuffer);

        VkSubmitInfo vSubmitInfo = {};
        vSubmitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        vSubmitInfo.commandBufferCount = 1;
        vSubmitInfo.pCommandBuffers = &aCommandBuffer;

        vkQueueSubmit(mGraphicsQueue, 1, &vSubmitInfo, VK_NULL_HANDLE);
        vkQueueWaitIdle(mGraphicsQueue);

        vkFreeCommandBuffers(mDevice, mCommandPool, 1, &aCommandBuffer);
    }

	void TransitionImageLayout(VkImage aImage, VkFormat aFormat, VkImageLayout aOldLayout, VkImageLayout aNewLayout) {
        VkCommandBuffer vCommandBuffer = BeginSingleTimeCommands();

        VkImageMemoryBarrier vBarrier = {};
        vBarrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        vBarrier.oldLayout = aOldLayout;
        vBarrier.newLayout = aNewLayout;
        vBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        vBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        vBarrier.image = aImage;

        if (aNewLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL) {
            vBarrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;

            if (HasStencilComponent(aFormat)) {
                vBarrier.subresourceRange.aspectMask |= VK_IMAGE_ASPECT_STENCIL_BIT;
            }
        } else {
            vBarrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        }

        vBarrier.subresourceRange.baseMipLevel = 0;
        vBarrier.subresourceRange.levelCount = 1;
        vBarrier.subresourceRange.baseArrayLayer = 0;
        vBarrier.subresourceRange.layerCount = 1;

        VkPipelineStageFlags vSourceStage;
        VkPipelineStageFlags vDestinationStage;

        if (aOldLayout == VK_IMAGE_LAYOUT_UNDEFINED && aNewLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL) {
            vBarrier.srcAccessMask = 0;
            vBarrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

            vSourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
            vDestinationStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        } else if (aOldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL && aNewLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL) {
            vBarrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            vBarrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

            vSourceStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
            vDestinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
        } else if (aOldLayout == VK_IMAGE_LAYOUT_UNDEFINED && aNewLayout == VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL) {
            vBarrier.srcAccessMask = 0;
            vBarrier.dstAccessMask = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

            vSourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
            vDestinationStage = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
        } else {
            assert(false);
        }

        vkCmdPipelineBarrier(
            vCommandBuffer,
            vSourceStage, vDestinationStage,
            0,
            0, nullptr,
            0, nullptr,
            1, &vBarrier
        );

        EndSingleTimeCommands(vCommandBuffer);
    }
};
