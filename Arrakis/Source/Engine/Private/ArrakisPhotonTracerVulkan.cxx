#include "ArrakisPhotonTracerVulkan.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

ArrakisPhotonTracerVulkan::ArrakisPhotonTracerVulkan(uint32_t aMaxPhotonCount, bool aVolumeOnly, VkDevice &aDevice) : 
    ArrakisPhotonTracer(aMaxPhotonCount, aVolumeOnly),
    mDevice(aDevice),
    mShaderManager(std::make_shared<ArrakisShaderManagerVulkan>())
{
    SetUpVulkan();
}

void ArrakisPhotonTracerVulkan::EmitPhotons(const std::vector<uint32_t> &aDistribution, const ArrakisLightManager &aLightManager)
{
    uint32_t vOffset = 0;
    for (uint32_t i = 0; i < aDistribution.size(); ++i) {
        ComputeEmission(vOffset, aDistribution[i], i);
        vOffset += aDistribution[i];
    }
}

void ArrakisPhotonTracerVulkan::TracePhotons(uint32_t aNumPhotons)
{
    //TODO
}

void ArrakisPhotonTracerVulkan::ComputeEmission(uint32_t aOffset, uint32_t aCount, uint32_t aLightIndex)
{

}

void ArrakisPhotonTracerVulkan::SetUpVulkan()
{
    //CreateRenderPass();
    CreatePipelineLayout();
    CreateShaderStage();
    CreatePipeline();
}

/*void ArrakisPhotonTracerVulkan::CreateRenderPass()
{
    VkResult U_ASSERT_ONLY vResult;

    std::vector<VkSubpassDependency> vSubPassDependencies;

    VkSubpassDescription vSubPass = {};
    vSubPass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_COMPUTE;
    vSubPass.colorAttachmentCount = 0;

    VkRenderPassCreateInfo vRenderPassInfo = {};
    vRenderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    vRenderPassInfo.attachmentCount = 0;
    //vRenderPassInfo.pAttachments = vAttachments.data();
    vRenderPassInfo.subpassCount = 1;
    vRenderPassInfo.pSubpasses = &vSubPass;
    vRenderPassInfo.dependencyCount = static_cast<uint32_t>(vSubPassDependencies.size());
    vRenderPassInfo.pDependencies = vSubPassDependencies.data();

    vResult = vkCreateRenderPass(mDevice, &vRenderPassInfo, nullptr, &mRenderPass);
    assert(vResult == VK_SUCCESS);
}*/

void ArrakisPhotonTracerVulkan::CreatePipelineLayout()
{
    VkResult U_ASSERT_ONLY vResult;

    VkPipelineLayoutCreateInfo vPipelineLayoutInfo = {};
    vPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;

    vResult = vkCreatePipelineLayout(mDevice, &vPipelineLayoutInfo, nullptr , &mPipelineLayout);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateShaderStage()
{
    std::string vEmissionShader = "D:/Arrakis/Arrakis/Shaders/photonemission.comp";//hard code for now       
	mShaderManager->Compile(vEmissionShader, mShaderStage, mDevice);
}

void ArrakisPhotonTracerVulkan::CreatePipeline()
{
    VkResult U_ASSERT_ONLY vResult;

    VkComputePipelineCreateInfo vPipelineInfo = {};
    vPipelineInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    vPipelineInfo.stage = mShaderStage;
    vPipelineInfo.layout = mPipelineLayout;

    vResult = vkCreateComputePipelines(mDevice, VK_NULL_HANDLE, 1, &vPipelineInfo, VK_NULL_HANDLE, &mPipeline);
    assert(vResult == VK_SUCCESS);
}

ArrakisPhotonTracerVulkan::~ArrakisPhotonTracerVulkan()
{
    //vkDestroyPipeline(mDevice, mPipeline, VK_NULL_HANDLE);
    //vkDestroyPipelineLayout(mDevice, mPipelineLayout, VK_NULL_HANDLE);
    //vkDestroyRenderPass(mDevice, mRenderPass, VK_NULL_HANDLE);
}