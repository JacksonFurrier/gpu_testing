#include "RHIVulkan/Public/RenderContextVulkan.h"

#include <assert.h>
#include <algorithm>
#include <iterator>
#include <vector>

#include "RHIVulkan/Public/BufferVulkan.h"
#include "RHIVulkan/Public/CommandBufferVulkan.h"
#include "RHIVulkan/Public/CommandQueueVulkan.h"
#include "RHIVulkan/Public/PipelineVulkan.h"
#include "RHIVulkan/Public/QueueManagerVulkan.h"
#include "RHIVulkan/Public/WindowVulkan.h"

#ifdef max
#    undef max
#endif

#ifdef min
#    undef min
#endif

#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif

RenderContextVulkan::RenderContextVulkan(DynamicRHIVulkan* aRHI)
  : mRHI(aRHI), mDevice(aRHI->mDevice), mBackbufferCount(1) {
    //graphics queue, not thread safe
    mPresentQueue = static_cast<CommandQueueVulkan*>(
      mDevice->GetQueueManager()->GetCommandQueue(QueueManager::GRAPHICS_BIT, false));
    //compute and transfer queue, thread safe
    mGlobalComputeQueue =
      static_cast<CommandQueueVulkan*>(mDevice->GetQueueManager()->GetCommandQueue(
        QueueManager::COMPUTE_BIT | QueueManager::TRANSFER_BIT, true));

    CreateBackbuffers();

    mTransientBuffers.push_back(makeUnique<BufferVulkan>());
    mTransientBuffers.push_back(makeUnique<BufferVulkan>());
    //mRenderPassCommandBuffer = gDynamicRHI->RHICreateCommandBuffer(mPresentQueue);
}

RenderContextVulkan::~RenderContextVulkan() {
    if (mSwapchain != VK_NULL_HANDLE) {
        vkDestroySwapchainKHR(mDevice->GetDevice(), mSwapchain, nullptr);
    }
}

CommandQueue* RenderContextVulkan::RHIGetGlobalComputeQueue() const {
    return mGlobalComputeQueue;
}

void RenderContextVulkan::RHISetSurface(Window* aWindow) {
    VkSurfaceCapabilitiesKHR vCapabilities;
    WindowVulkan* vWindow = static_cast<WindowVulkan*>(aWindow);
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(mDevice->mPhysDevice, vWindow->GetSurface(),
                                              &vCapabilities);
    uint32_t vFormatCount;
    std::vector<VkSurfaceFormatKHR> vFormats;
    vkGetPhysicalDeviceSurfaceFormatsKHR(mDevice->mPhysDevice, vWindow->GetSurface(), &vFormatCount,
                                         nullptr);

    assert(vFormatCount != 0);
    vFormats.resize(vFormatCount);
    vkGetPhysicalDeviceSurfaceFormatsKHR(mDevice->mPhysDevice, vWindow->GetSurface(), &vFormatCount,
                                         vFormats.data());

    uint32_t vPresentModeCount;
    std::vector<VkPresentModeKHR> vPresentModes;
    vkGetPhysicalDeviceSurfacePresentModesKHR(mDevice->mPhysDevice, vWindow->GetSurface(),
                                              &vPresentModeCount, nullptr);

    assert(vPresentModeCount != 0);
    vPresentModes.resize(vPresentModeCount);
    vkGetPhysicalDeviceSurfacePresentModesKHR(mDevice->mPhysDevice, vWindow->GetSurface(),
                                              &vPresentModeCount, vPresentModes.data());

    mSurfaceFormat = chooseSwapSurfaceFormat(vFormats);
    mPresentMode = chooseSwapPresentMode(vPresentModes);
    mExtent = chooseSwapExtent(vCapabilities, vWindow->GetWidth(), vWindow->GetHeight());
    mSwapchainSize = vCapabilities.minImageCount + 1;
    if (vCapabilities.maxImageCount > 0 && mSwapchainSize > vCapabilities.maxImageCount) {
        mSwapchainSize = vCapabilities.maxImageCount;
    }

    if (vCapabilities.minImageCount > mSwapchainSize)
        mSwapchainSize = vCapabilities.minImageCount;
    else if (vCapabilities.maxImageCount < mSwapchainSize)
        mSwapchainSize = vCapabilities.maxImageCount;

    //TODO should be checked at queue creation, the selected queue might not support presentation
    VkBool32 vPresentationSupported;
    assert(vkGetPhysicalDeviceSurfaceSupportKHR(mDevice->mPhysDevice,
                                                mPresentQueue->GetFamilyIndex(),
                                                vWindow->GetSurface(), &vPresentationSupported)
           == VK_SUCCESS);
    assert(vPresentationSupported == VK_TRUE);

    VkSwapchainCreateInfoKHR vCreateInfo = {};
    vCreateInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    vCreateInfo.surface = vWindow->GetSurface();
    vCreateInfo.minImageCount = mSwapchainSize;
    vCreateInfo.imageFormat = mSurfaceFormat.format;
    vCreateInfo.imageColorSpace = mSurfaceFormat.colorSpace;
    vCreateInfo.imageExtent = mExtent;
    vCreateInfo.imageArrayLayers = 1;
    vCreateInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

    vCreateInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    vCreateInfo.queueFamilyIndexCount = 0;      // Optional
    vCreateInfo.pQueueFamilyIndices = nullptr;  // Optional
    vCreateInfo.preTransform = vCapabilities.currentTransform;
    vCreateInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    vCreateInfo.presentMode = mPresentMode;
    vCreateInfo.clipped = VK_TRUE;
    vCreateInfo.oldSwapchain = VK_NULL_HANDLE;

    assert(vkCreateSwapchainKHR(mDevice->GetDevice(), &vCreateInfo, nullptr, &mSwapchain)
           == VK_SUCCESS);

    vkGetSwapchainImagesKHR(mDevice->GetDevice(), mSwapchain, &mSwapchainSize, nullptr);
    mSwapChainImages.resize(mSwapchainSize);
    mSwapChainImageViews.resize(mSwapchainSize);
    vkGetSwapchainImagesKHR(mDevice->GetDevice(), mSwapchain, &mSwapchainSize,
                            mSwapChainImages.data());

    VkFormat vDepthFormat = mDevice->FindSupportedFormat(
      {VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT, VK_FORMAT_D24_UNORM_S8_UINT},
      VK_IMAGE_TILING_OPTIMAL, VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT);

    CreateRenderPass(vDepthFormat);

    mFrameBuffers.resize(mSwapchainSize);

    mSwapChainDepthImages.resize(mSwapchainSize);
    mSwapChainDepthImageViews.resize(mSwapchainSize);
    mRenderPassCommandBuffers.resize(mSwapchainSize);
    mSwapChainDepthImageMemories.resize(mSwapchainSize);
    for (size_t i = 0; i < mRenderPassCommandBuffers.size(); i++)
        mRenderPassCommandBuffers[i] = mRHI->RHICreateCommandBuffer(mPresentQueue);

    for (size_t i = 0; i < mSwapChainImages.size(); i++) {
        VkImageViewCreateInfo vImageViewCreateInfo = {};
        vImageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        vImageViewCreateInfo.image = mSwapChainImages[i];
        vImageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        vImageViewCreateInfo.format = mSurfaceFormat.format;
        vImageViewCreateInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        vImageViewCreateInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        vImageViewCreateInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        vImageViewCreateInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        vImageViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        vImageViewCreateInfo.subresourceRange.baseMipLevel = 0;
        vImageViewCreateInfo.subresourceRange.levelCount = 1;
        vImageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
        vImageViewCreateInfo.subresourceRange.layerCount = 1;
        assert(vkCreateImageView(mDevice->GetDevice(), &vImageViewCreateInfo, nullptr,
                                 &mSwapChainImageViews[i])
               == VK_SUCCESS);

        // Depth stencil
        VkImageCreateInfo vDepthImageInfo = {};
        vDepthImageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        vDepthImageInfo.imageType = VK_IMAGE_TYPE_2D;
        vDepthImageInfo.extent.width = mExtent.width;
        vDepthImageInfo.extent.height = mExtent.height;
        vDepthImageInfo.extent.depth = 1;
        vDepthImageInfo.mipLevels = 1;
        vDepthImageInfo.arrayLayers = 1;
        vDepthImageInfo.format = vDepthFormat;
        vDepthImageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        vDepthImageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        vDepthImageInfo.usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
        vDepthImageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        vDepthImageInfo.flags = 0;

        assert(
          vkCreateImage(mDevice->GetDevice(), &vDepthImageInfo, nullptr, &mSwapChainDepthImages[i])
          == VK_SUCCESS);

        VkMemoryRequirements vMemRequirements;
        vkGetImageMemoryRequirements(mDevice->GetDevice(), mSwapChainDepthImages[i],
                                     &vMemRequirements);

        VkMemoryAllocateInfo vDepthImageMemoryAllocInfo = {};
        vDepthImageMemoryAllocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        vDepthImageMemoryAllocInfo.allocationSize = vMemRequirements.size;
        vDepthImageMemoryAllocInfo.memoryTypeIndex = mDevice->FindMemoryType(
          vMemRequirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

        assert(vkAllocateMemory(mDevice->GetDevice(), &vDepthImageMemoryAllocInfo, nullptr,
                                &mSwapChainDepthImageMemories[i])
               == VK_SUCCESS);

        vkBindImageMemory(mDevice->GetDevice(), mSwapChainDepthImages[i],
                          mSwapChainDepthImageMemories[i], 0);

        VkImageViewCreateInfo vDepthImageViewCreateInfo = {};
        vDepthImageViewCreateInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        vDepthImageViewCreateInfo.image = mSwapChainDepthImages[i];
        vDepthImageViewCreateInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        vDepthImageViewCreateInfo.format = vDepthFormat;
        vDepthImageViewCreateInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
        vDepthImageViewCreateInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
        vDepthImageViewCreateInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
        vDepthImageViewCreateInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
        vDepthImageViewCreateInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT;
        vDepthImageViewCreateInfo.subresourceRange.baseMipLevel = 0;
        vDepthImageViewCreateInfo.subresourceRange.levelCount = 1;
        vDepthImageViewCreateInfo.subresourceRange.baseArrayLayer = 0;
        vDepthImageViewCreateInfo.subresourceRange.layerCount = 1;
        assert(vkCreateImageView(mDevice->GetDevice(), &vDepthImageViewCreateInfo, nullptr,
                                 &mSwapChainDepthImageViews[i])
               == VK_SUCCESS);

        //Framebuffer

        std::vector<VkImageView> vAttachments = {mSwapChainImageViews[i],
                                                 mSwapChainDepthImageViews[i]};

        VkFramebufferCreateInfo vFramebufferInfo = {};
        vFramebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        vFramebufferInfo.renderPass = mRenderPass;
        vFramebufferInfo.attachmentCount = vAttachments.size();
        vFramebufferInfo.pAttachments = vAttachments.data();
        vFramebufferInfo.width = mExtent.width;
        vFramebufferInfo.height = mExtent.height;
        vFramebufferInfo.layers = 1;

        assert(
          vkCreateFramebuffer(mDevice->GetDevice(), &vFramebufferInfo, nullptr, &mFrameBuffers[i])
          == VK_SUCCESS);
    }
}

void RenderContextVulkan::RHISetPipeline(Pipeline* aPipeline) {
    mPipeline = aPipeline;
    /*mRenderPassCommandBuffers.resize(mSwapchainSize);
    for (size_t i = 0; i < mRenderPassCommandBuffers.size(); i++) {
        VkRenderPassBeginInfo vRenderPassInfo = {};
        vRenderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        vRenderPassInfo.renderPass = mRenderPass;
        vRenderPassInfo.framebuffer = mFrameBuffers[i];
        vRenderPassInfo.renderArea.offset = {0, 0};
        vRenderPassInfo.renderArea.extent = mExtent;
        VkClearValue vClearColor = {0.0f, 0.0f, 0.0f, 1.0f};
        vRenderPassInfo.clearValueCount = 1;
        vRenderPassInfo.pClearValues = &vClearColor;

        mRenderPassCommandBuffers[i] = gDynamicRHI->RHICreateCommandBuffer(mPresentQueue);

        mRenderPassCommandBuffers[i]->StartRecording(CommandBuffer::RENDER_PASS_CONTINUE);
        VkCommandBuffer vCommandBuffer =
          static_cast<CommandBufferVulkan*>(mRenderPassCommandBuffers[i])
            ->GetCommandBuffer();
        vkCmdBeginRenderPass(vCommandBuffer, &vRenderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
        mRenderPassCommandBuffers[i]->BindPipeline(aPipeline);
        VkBuffer vVertexBuffers[] = {static_cast<BufferVulkan*>(aVertexBuffer)->getBuffer()};
        VkDeviceSize vOffsets[] = {0};
        vkCmdBindVertexBuffers(vCommandBuffer, 0, 1, vVertexBuffers, vOffsets);
        vkCmdDraw(vCommandBuffer, 3, 1, 0, 0);
        vkCmdEndRenderPass(vCommandBuffer);

        mRenderPassCommandBuffers[i]->FinishRecording();
    }*/
}

void RenderContextVulkan::CreateRenderPass(VkFormat aDepthFormat) {
    VkAttachmentDescription vColorAttachment = {};
    vColorAttachment.format = mSurfaceFormat.format;
    vColorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
    vColorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    vColorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    vColorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    vColorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    vColorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    vColorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference vColorAttachmentRef = {};
    vColorAttachmentRef.attachment = 0;
    vColorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

    VkAttachmentDescription vDepthAttachment = {};
    vDepthAttachment.format = aDepthFormat;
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

    VkSubpassDescription vSubpass = {};
    vSubpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    vSubpass.colorAttachmentCount = 1;
    vSubpass.pColorAttachments = &vColorAttachmentRef;
    vSubpass.pDepthStencilAttachment = &vDepthAttachmentRef;

    VkSubpassDependency vDependency = {};
    vDependency.srcSubpass = VK_SUBPASS_EXTERNAL;
    vDependency.dstSubpass = 0;
    vDependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    vDependency.srcAccessMask = 0;
    vDependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    vDependency.dstAccessMask =
      VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;

    std::array<VkAttachmentDescription, 2> vAttachments = {vColorAttachment, vDepthAttachment};
    VkRenderPassCreateInfo vRenderPassInfo = {};
    vRenderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    vRenderPassInfo.attachmentCount = vAttachments.size();
    vRenderPassInfo.pAttachments = vAttachments.data();
    vRenderPassInfo.subpassCount = 1;
    vRenderPassInfo.pSubpasses = &vSubpass;
    vRenderPassInfo.dependencyCount = 1;
    vRenderPassInfo.pDependencies = &vDependency;
    assert(vkCreateRenderPass(mDevice->GetDevice(), &vRenderPassInfo, nullptr, &mRenderPass)
           == VK_SUCCESS);
}

VkSurfaceFormatKHR RenderContextVulkan::chooseSwapSurfaceFormat(
  const std::vector<VkSurfaceFormatKHR>& aAvailableFormats) const {
    //https://vulkan-tutorial.com/Drawing_a_triangle/Presentation/Swap_chain
    assert(aAvailableFormats.size() > 0);
    if (aAvailableFormats.size() == 1 && aAvailableFormats[0].format == VK_FORMAT_UNDEFINED) {
        return {VK_FORMAT_B8G8R8A8_UNORM, VK_COLOR_SPACE_SRGB_NONLINEAR_KHR};
    }
    else {
        for (const auto& availableFormat : aAvailableFormats) {
            if (availableFormat.format == VK_FORMAT_B8G8R8A8_UNORM
                && availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
                return availableFormat;
            }
        }
    }
    return aAvailableFormats[0];
}

VkPresentModeKHR RenderContextVulkan::chooseSwapPresentMode(
  const std::vector<VkPresentModeKHR> aAvailablePresentModes) const {
    //https://vulkan-tutorial.com/Drawing_a_triangle/Presentation/Swap_chain
    VkPresentModeKHR bestMode = VK_PRESENT_MODE_FIFO_KHR;

    for (const auto& availablePresentMode : aAvailablePresentModes) {
        if (availablePresentMode == VK_PRESENT_MODE_MAILBOX_KHR) {
            return availablePresentMode;
        }
        else if (availablePresentMode == VK_PRESENT_MODE_IMMEDIATE_KHR) {
            bestMode = availablePresentMode;
        }
    }

    return bestMode;
}

VkExtent2D RenderContextVulkan::chooseSwapExtent(
  const VkSurfaceCapabilitiesKHR& vCapabilities, uint32_t aWindowWidth,
  uint32_t aWindowHeight) const {
    if (vCapabilities.currentExtent.width != std::numeric_limits<uint32_t>::max()) {
        return vCapabilities.currentExtent;
    }
    else {
        VkExtent2D actualExtent = {aWindowWidth, aWindowHeight};

        actualExtent.width =
          std::max(vCapabilities.minImageExtent.width,
                   std::min(vCapabilities.maxImageExtent.width, actualExtent.width));
        actualExtent.height =
          std::max(vCapabilities.minImageExtent.height,
                   std::min(vCapabilities.maxImageExtent.height, actualExtent.height));

        return actualExtent;
    }
}

// void RenderContextVulkan::CreateCommandPool() {
//     VkResult U_ASSERT_ONLY vResult;

//     const uint8_t vGraphics = QueueIndex::Graphics;
//     const uint8_t vCompute = QueueIndex::Compute;
//     const uint8_t vTransfer = QueueIndex::Transfer;

//     const auto* vDevice = mRHI->mDevice;

//     /*VkCommandPoolCreateInfo vPoolInfo = {};
//     vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
//     vPoolInfo.queueFamilyIndex = vDevice->mQueueFamily[vCompute];

//     vResult = vkCreateCommandPool(vDevice->GetDevice(), &vPoolInfo, nullptr, &mComputePool);
//     assert(vResult == VK_SUCCESS);

//     vPoolInfo = {};
//     vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
//     vPoolInfo.queueFamilyIndex = vDevice->mQueueFamily[vGraphics];

//     vResult = vkCreateCommandPool(vDevice->GetDevice(), &vPoolInfo, nullptr, &mGraphicsPool);
//     assert(vResult == VK_SUCCESS);*/

//     //TODO
// }

void RenderContextVulkan::CreateBackbuffers() {
    VkResult U_ASSERT_ONLY vResult;
    VkSemaphoreCreateInfo vSemaphoreInfo = {};
    vSemaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

    VkFenceCreateInfo vFenceInfo = {};
    vFenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    vFenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    const uint32_t vCount = mBackbufferCount;
    for (uint32_t i = 0; i < vCount; i++) {
        Backbuffer vBuffer = {};
        vBuffer.mImageIndex = i;

        vResult = vkCreateSemaphore(mDevice->GetDevice(), &vSemaphoreInfo, nullptr,
                                    &vBuffer.mAcquireSemaphore);
        assert(vResult == VK_SUCCESS);

        vResult = vkCreateSemaphore(mDevice->GetDevice(), &vSemaphoreInfo, nullptr,
                                    &vBuffer.mRenderSemaphore);
        assert(vResult == VK_SUCCESS);

        vResult = vkCreateSemaphore(mDevice->GetDevice(), &vSemaphoreInfo, nullptr,
                                    &vBuffer.mGuiRenderSemaphore);
        assert(vResult == VK_SUCCESS);

        vResult = vkCreateFence(mDevice->GetDevice(), &vFenceInfo, nullptr, &vBuffer.mPresentFence);
        assert(vResult == VK_SUCCESS);

        mBackbuffers.push(vBuffer);
    }
}

void RenderContextVulkan::AcquireBackBuffer() {
    VkResult U_ASSERT_ONLY vResult;

    if (false && mAcquiredBackbuffer.mAcquireSemaphore != VK_NULL_HANDLE)
        return;

    auto& vBuffer = mBackbuffers.front();

    vResult = vkWaitForFences(mDevice->GetDevice(), 1, &vBuffer.mPresentFence, true, UINT64_MAX);
    assert(vResult == VK_SUCCESS);

    vResult = vkResetFences(mDevice->GetDevice(), 1, &vBuffer.mPresentFence);
    assert(vResult == VK_SUCCESS);

    vResult =
      vkAcquireNextImageKHR(mDevice->GetDevice(), mSwapchain, UINT64_MAX, vBuffer.mAcquireSemaphore,
                            VK_NULL_HANDLE, &vBuffer.mImageIndex);
    assert(vResult == VK_SUCCESS);

    mAcquiredBackbuffer = vBuffer;
    mBackbuffers.pop();
}

void RenderContextVulkan::Present() {
    // UpdateCamera(); just a placeholder for now on
    VkResult U_ASSERT_ONLY vResult;

    const auto& vBuffer = mAcquiredBackbuffer;

    VkSemaphore mWaitSemaphores[] = {
      vBuffer.mRenderSemaphore /*, vBuffer.mGuiRenderSemaphore*/};  //TODO

    VkPresentInfoKHR vPresentInfo = {};
    vPresentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    vPresentInfo.waitSemaphoreCount = 1; /* 2 */  //TODO
    vPresentInfo.pWaitSemaphores = mWaitSemaphores;
    vPresentInfo.swapchainCount = 1;
    vPresentInfo.pSwapchains = &mSwapchain;
    vPresentInfo.pImageIndices = &vBuffer.mImageIndex;

    //Lock is not neccessary if it is ensured that the queue is not concurrent
    mPresentQueue->ManualLock();
    //This can be done in advance to avoid pointer usage
    auto vQueue = mPresentQueue->ManualGetQueue();

    //TODO this line thowrs an exception according to vscode, but there seems to be no problem
    //disabling the pause on all exceptions option is a workaround, everything works just fine
    vResult = vkQueuePresentKHR(vQueue, &vPresentInfo);
    assert(vResult == VK_SUCCESS);

    vResult = vkQueueSubmit(vQueue, 0, nullptr, vBuffer.mPresentFence);
    assert(vResult == VK_SUCCESS);

    mPresentQueue->ManualUnlock();

    mBackbuffers.push(vBuffer);
    //std::cout << "debug: present complete\n";
}

void RenderContextVulkan::RHIWaitComputeFence() {
}

void RenderContextVulkan::RHISetComputeShader() {
}

void RenderContextVulkan::RHIDispatchComputeShader(uint32_t aGroupSizeX,
                                                          uint32_t aGroupSizeY,
                                                          uint32_t aGroupSizeZ) const {
    /*VkCommandBufferAllocateInfo allocInfo = {};
    allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocInfo.commandPool = mComputePool;
    allocInfo.commandBufferCount = 1;
    VkCommandBuffer vCommandBuffer;
    vkAllocateCommandBuffers(mRHI->mDevice->GetDevice(), &allocInfo, &vCommandBuffer);
    VkCommandBufferBeginInfo beginInfo = {};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    vkBeginCommandBuffer(vCommandBuffer, &beginInfo);

    vkCmdBindPipeline(vCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, pipeline);

    std::vector<VkDescriptorSet> sets = {descriptorSet};
    vkCmdBindDescriptorSets(vCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, pipelineLayout, 0,
                            sets.size(), sets.data(), 0, nullptr);

    vkCmdDispatch(vCommandBuffer, aGroupSizeX, aGroupSizeY, aGroupSizeZ);

    vkEndCommandBuffer(vCommandBuffer);
    VkSubmitInfo submitInfo = {};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &vCommandBuffer;
    vkQueueSubmit(queue, 1, &submitInfo, VK_NULL_HANDLE);
    vkQueueWaitIdle(queue);
    vkFreeCommandBuffers(mRHI->mDevice->GetDevice(), mComputePool, 1, &vCommandBuffer);*/
}

void RenderContextVulkan::RHIDispatchIndirectComputeShader() {
}

void RenderContextVulkan::RHISetShaderTexture() {
}

void RenderContextVulkan::RHISetShaderSampler() {
}

void RenderContextVulkan::RHISetShaderBuffer() {
}

void RenderContextVulkan::RHISetShaderParameter() {
}

void RenderContextVulkan::RHIPushEvent(Event& aEvent) {
}

void RenderContextVulkan::RHIPopEvent() {
}

void RenderContextVulkan::RHISubmitCommandsHint() {
}  //submission of command buffer to the GPU

void RenderContextVulkan::RHISetMultipleViewports() {
}  //TODO:  VR/AR

void RenderContextVulkan::RHICopyToResolveTarget() {
}  // Explicitly resolves from readable -> writable

void RenderContextVulkan::RHITransitionResources() {
}  // Explicit transition from Gfx -> Gfx and Gfx -> Compute

// For rendering and some interactions with compute
void RenderContextVulkan::RHIBeginFrame() {
    AcquireBackBuffer();

    VkRenderPassBeginInfo vRenderPassInfo = {};
    vRenderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    vRenderPassInfo.renderPass = mRenderPass;
    vRenderPassInfo.framebuffer = mFrameBuffers[mAcquiredBackbuffer.mImageIndex];
    vRenderPassInfo.renderArea.offset = {0, 0};
    vRenderPassInfo.renderArea.extent = mExtent;
    VkClearValue vColor, vDepth;
    vColor.color = {0.0f, 0.0f, 0.0f, 1.0f};
    vDepth.depthStencil = {1, 0};
    std::vector<VkClearValue> vClearValues{vColor, vDepth};
    vRenderPassInfo.clearValueCount = vClearValues.size();
    vRenderPassInfo.pClearValues = vClearValues.data();

    mRenderPassCommandBuffers[mAcquiredBackbuffer.mImageIndex]->StartRecording(
      CommandBuffer::SINGLE_TIME);
    VkCommandBuffer vCommandBuffer =
      static_cast<CommandBufferVulkan*>(
        mRenderPassCommandBuffers[mAcquiredBackbuffer.mImageIndex].get())
        ->GetCommandBuffer();
    vkCmdBeginRenderPass(vCommandBuffer, &vRenderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
    mRenderPassCommandBuffers[mAcquiredBackbuffer.mImageIndex]->BindPipeline(mPipeline);
}

void RenderContextVulkan::RHIDrawTriangleList(uint32_t aTriangleCount,
                                                     Buffer* aBuffer) {
    VkCommandBuffer vCommandBuffer =
      static_cast<CommandBufferVulkan*>(
        mRenderPassCommandBuffers[mAcquiredBackbuffer.mImageIndex].get())
        ->GetCommandBuffer();

    auto vBuffer = static_cast<BufferVulkan*>(aBuffer)->getBuffer();

    VkDeviceSize vOffset = 0;
    vkCmdBindVertexBuffers(vCommandBuffer, 0, 1, &vBuffer, &vOffset);
    vkCmdDraw(vCommandBuffer, aTriangleCount, 1, 0, 0);
}

void RenderContextVulkan::RHIEndFrame() {
    VkCommandBuffer vCommandBuffer =
      static_cast<CommandBufferVulkan*>(
        mRenderPassCommandBuffers[mAcquiredBackbuffer.mImageIndex].get())
        ->GetCommandBuffer();
    vkCmdEndRenderPass(vCommandBuffer);
    mRenderPassCommandBuffers[mAcquiredBackbuffer.mImageIndex]->FinishRecording();

    VkSubmitInfo vSubmitInfo = {};
    vSubmitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

    VkSemaphore vWaitSemaphores[] = {mAcquiredBackbuffer.mAcquireSemaphore};
    VkPipelineStageFlags wWaitStages[] = {VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
    vSubmitInfo.waitSemaphoreCount = 1;
    vSubmitInfo.pWaitSemaphores = vWaitSemaphores;
    vSubmitInfo.pWaitDstStageMask = wWaitStages;
    vSubmitInfo.commandBufferCount = 1;
    vSubmitInfo.pCommandBuffers = &vCommandBuffer;

    VkSemaphore vSignalSemaphores[] = {mAcquiredBackbuffer.mRenderSemaphore};
    vSubmitInfo.signalSemaphoreCount = 1;
    vSubmitInfo.pSignalSemaphores = vSignalSemaphores;

    mPresentQueue->ManualLock();
    assert(vkQueueSubmit(mPresentQueue->ManualGetQueue(), 1, &vSubmitInfo, VK_NULL_HANDLE)
           == VK_SUCCESS);
    mPresentQueue->ManualUnlock();

    Present();
}

CommandBuffer* RenderContextVulkan::RHIGetFrameCommandBuffer() const {
    return mRenderPassCommandBuffers[mAcquiredBackbuffer.mImageIndex].get();
}

void RenderContextVulkan::RHIResizeAllTransientBuffers(CommandBuffer* aCommandBuffer,
                                                              uint32_t aSize) {
    for (auto& vTransientBuffer : mTransientBuffers) {
        vTransientBuffer->Resize(aCommandBuffer, aSize);
    }
}

void RenderContextVulkan::RHIBeginScene() {
}

void RenderContextVulkan::RHIEndScene() {
}

void RenderContextVulkan::RHISetStreamSource() {
}

void RenderContextVulkan::RHISetRasterizerState() {
}

void RenderContextVulkan::RHISetViewPort() {
}
void RenderContextVulkan::RHISetStereoViewport() {
}  //TODO: VR/AR

void RenderContextVulkan::SetScissorRect() {
}

void RenderContextVulkan::RHISetDepthStencilState() {
}

void RenderContextVulkan::RHISetBlendState() {
}
void RenderContextVulkan::RHISetBlendFactor() {
}

//additional settings
void RenderContextVulkan::RHISetShaderResourceViewParameter() {
}

//setting render targets
void RenderContextVulkan::RHISetRenderTargets() {
}

void RenderContextVulkan::RHISetRenderTarget() {
}  //Do we really need this?

void RenderContextVulkan::RHISetRenderTargetsAndClear() {
}

void RenderContextVulkan::RHISetRenderTargetAndClear() {
}

//target setting functions
void RenderContextVulkan::RHIBindClearMRTValues() {
}

//drawing commands
void RenderContextVulkan::RHIDrawPrimitive() {
}

void RenderContextVulkan::RHIDrawPrimitiveIndirect() {
}

void RenderContextVulkan::RHIDrawIndexedIndirect() {
}

void RenderContextVulkan::RHIDrawIndexedPrimitive() {
}

void RenderContextVulkan::RHIDrawIndexedPrimitiveIndirect() {
}