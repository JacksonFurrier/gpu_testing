#include "ArrakisRenderer.h"

ArrakisRenderer::ArrakisRenderer(const uint32_t aThreadCount, ArrakisRenderInfo::tPtr& aInfoPtr,
                    const uint32_t aFramebufferCount, ArrakisRenderContextVulkan::tPtr aRenderContext) :
                    mThreadCount(aThreadCount),
                    mInfoPtr(aInfoPtr),
                    mFramebufferCount(aFramebufferCount),
                    mRenderContext(aRenderContext)

{
    
}

void ArrakisRenderer::Init()
{
    InitRenderPass();
    //InitPipelines();
    mPrimitives.push_back(std::make_shared<ArrakisDefaultRenderer>());

    for (auto &p : mPrimitives) {
        p->Init();
    }
}

void ArrakisRenderer::Render()
{
    mRenderInfo->AcquireBackBuffer();       //TODO: Do this asyncron before the presentation
}

void ArrakisDefaultRenderer::InitRenderPass() {

    VkResult U_ASSERT_ONLY vResult;

    VkAttachmentDescription vAttachment = {};
    vAttachment.format = mRenderContext->mFormat;
    vAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
    vAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    vAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    vAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    vAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

    VkAttachmentReference vAttachmentRef = {};
    vAttachmentRef.attachment = 0;
    vAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;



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


    VkSubpassDescription vSubPass = {};
    vSubPass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    vSubPass.colorAttachmentCount = 1;
    vSubPass.pColorAttachments = &vAttachmentRef;
    vSubPass.pDepthStencilAttachment = &vDepthAttachmentRef;

    std::array<VkSubpassDependency, 2> vSubPassDependencies;
    vSubPassDependencies[0].srcSubpass = VK_SUBPASS_EXTERNAL;
    vSubPassDependencies[0].dstSubpass = 0;
    vSubPassDependencies[0].srcStageMask = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
    vSubPassDependencies[0].dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    vSubPassDependencies[0].srcAccessMask = VK_ACCESS_MEMORY_READ_BIT;
    vSubPassDependencies[0].dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
                                            VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    vSubPassDependencies[0].dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;

    vSubPassDependencies[1].srcSubpass = 0;
    vSubPassDependencies[1].dstSubpass = VK_SUBPASS_EXTERNAL;
    vSubPassDependencies[1].srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    vSubPassDependencies[1].dstStageMask = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
    vSubPassDependencies[1].srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT |
        VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    vSubPassDependencies[1].dstAccessMask = VK_ACCESS_MEMORY_READ_BIT;
    vSubPassDependencies[1].dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;

    std::array<VkAttachmentDescription, 2> vAttachments = {vAttachment, vDepthAttachment};
    VkRenderPassCreateInfo vRenderPassInfo = {};
    vRenderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    vRenderPassInfo.attachmentCount = vAttachments.size();
    vRenderPassInfo.pAttachments = vAttachments.data();
    vRenderPassInfo.subpassCount = 1;
    vRenderPassInfo.pSubpasses = &vSubPass;
    vRenderPassInfo.dependencyCount = static_cast<uint32_t>(vSubPassDependencies.size());
    vRenderPassInfo.pDependencies = vSubPassDependencies.data();

    vResult = vkCreateRenderPass(mRenderContext->mDevice, &vRenderPassInfo, nullptr, &mRenderPass);
    assert(vResult == VK_SUCCESS);
}
