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
        
    }
    
	uint32_t mComputeQueueFamily;
    uint32_t mTransferQueueFamily;
	VkQueue mComputeQueue;
    VkQueue mTransferQueue;

	VkDescriptorSetLayout mComputeDescSetLayout;
	VkDescriptorSet mComputeDescriptorSet;
	VkPipelineLayout mComputePipelineLayout;

	uint32_t mPresentQueueFamily;
    VkQueue mPresentQueue;

	VkDevice mDevice;

    VkSwapchainKHR mSwapchain;
    VkExtent2D mExtent;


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
};
