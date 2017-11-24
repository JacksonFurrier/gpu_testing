#include "ArrakisPhotonTracerVulkan.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

ArrakisPhotonTracerVulkan::ArrakisPhotonTracerVulkan(const ArrakisLightManager &aLightManager, uint32_t aMaxPhotonCount, bool aVolumeOnly, VkDevice &aDevice, ArrakisRenderContextVulkan::tPtr aRenderContext, const std::vector<VkMemoryPropertyFlags> *aMemoryFlags) : 
    ArrakisPhotonTracer(aLightManager, aMaxPhotonCount, aVolumeOnly),
    mDevice(aDevice),
    mShaderManager(std::make_shared<ArrakisShaderManagerVulkan>()),
    mRenderContext(aRenderContext)
{
    SetUpVulkan(*aMemoryFlags);
}

void ArrakisPhotonTracerVulkan::EmitPhotons(const std::vector<uint32_t> &aDistribution)
{
    //just for now
    WriteLightSources();

    uint32_t vOffset = 0;
    for (uint32_t i = 0; i < aDistribution.size(); ++i) {
        ComputeEmission(vOffset, aDistribution[i], i);
        vOffset += aDistribution[i];
    }



    VkResult U_ASSERT_ONLY vResult;

    std::vector<ArrakisPhotonTracer::EmissionData> vBuffer(vOffset);
    ArrakisPhotonTracer::EmissionData *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mPhotonMemOffset, mPhotonSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    for (int i = 0; i < vOffset; ++i) {
        vBuffer[i] = *vBufferData;
        vBufferData++;
    }


    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::TracePhotons(uint32_t aNumPhotons)
{
    //TODO
}

void ArrakisPhotonTracerVulkan::ComputeEmission(uint32_t aOffset, uint32_t aCount, uint32_t aLightIndex)
{

    WritemEmissionParameters(EmissionParameters(aOffset, aCount, aLightIndex));

    VkResult U_ASSERT_ONLY vResult;
    //for now use single time command buffers

    VkCommandBufferAllocateInfo vAllocInfo = {};
    vAllocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    vAllocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    vAllocInfo.commandPool = mCommandPool;
    vAllocInfo.commandBufferCount = 1;

    VkCommandBuffer vCommandBuffer;
    vResult = vkAllocateCommandBuffers(mDevice, &vAllocInfo, &vCommandBuffer);
    assert(vResult == VK_SUCCESS);

    VkCommandBufferBeginInfo vBeginInfo = {};
    vBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    vBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vResult = vkBeginCommandBuffer(vCommandBuffer, &vBeginInfo);
    assert(vResult == VK_SUCCESS);

    vkCmdBindPipeline(vCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, mPipeline);

    std::vector<uint32_t> vDynamicOffsets(NUM_BLOCKS, 0);

    vkCmdBindDescriptorSets(vCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, mPipelineLayout, 0, 1, &mDescriptorSet, vDynamicOffsets.size(), vDynamicOffsets.data());

	vkCmdDispatch(vCommandBuffer, aCount, 1, 1);



    vResult = vkEndCommandBuffer(vCommandBuffer);
    assert(vResult == VK_SUCCESS);

    VkSubmitInfo vSubmitInfo = {};
    vSubmitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    vSubmitInfo.commandBufferCount = 1;
    vSubmitInfo.pCommandBuffers = &vCommandBuffer;

    vResult = vkQueueWaitIdle(mComputeQueue);
    assert(vResult == VK_SUCCESS);
    vResult = vkQueueSubmit(mComputeQueue, 1, &vSubmitInfo, VK_NULL_HANDLE);
    assert(vResult == VK_SUCCESS);
    vResult = vkQueueWaitIdle(mComputeQueue);
    assert(vResult == VK_SUCCESS);

    vkFreeCommandBuffers(mDevice, mCommandPool, 1, &vCommandBuffer);
}

void ArrakisPhotonTracerVulkan::WriteLightSources()
{
    VkResult U_ASSERT_ONLY vResult;

    uint8_t *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mLightSourceMemOffset, mLightSourceSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    mLightManager.Write(vBufferData);

    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::WritemEmissionParameters(const EmissionParameters &aParams)
{
    VkResult U_ASSERT_ONLY vResult;

    EmissionParameters *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mEmissionParamMemOffset, mEmissionParamSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    *vBufferData = aParams;

    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::MakeDescriptorWriteInfo(uint32_t aBinding, VkBuffer aBuffer, VkDescriptorSet aDescriptorSet, VkDescriptorBufferInfo &aDescriptorBufferInfo, VkWriteDescriptorSet &aWriteDescriptorSet) const
{
    aDescriptorBufferInfo.buffer = aBuffer;
    aDescriptorBufferInfo.offset = 0;
    aDescriptorBufferInfo.range = VK_WHOLE_SIZE;

    aWriteDescriptorSet.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    aWriteDescriptorSet.dstSet = aDescriptorSet;
    aWriteDescriptorSet.dstBinding = aBinding;
    aWriteDescriptorSet.dstArrayElement = 0;
    aWriteDescriptorSet.descriptorCount = 1;
    aWriteDescriptorSet.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    aWriteDescriptorSet.pBufferInfo = &aDescriptorBufferInfo;
}

void ArrakisPhotonTracerVulkan::WriteDescriptorSet()
{
    std::vector<VkDescriptorBufferInfo> vDescriptorBufferInfo(NUM_BLOCKS);
    std::vector<VkWriteDescriptorSet> vDesctiptorWrites(NUM_BLOCKS);

    MakeDescriptorWriteInfo(0, mEmissionParamBuffer, mDescriptorSet, vDescriptorBufferInfo[0], vDesctiptorWrites[0]);
    MakeDescriptorWriteInfo(1, mPhotonBuffer, mDescriptorSet, vDescriptorBufferInfo[1], vDesctiptorWrites[1]);
    MakeDescriptorWriteInfo(2, mLightSourceBuffer, mDescriptorSet, vDescriptorBufferInfo[2], vDesctiptorWrites[2]);

    vkUpdateDescriptorSets(mDevice, static_cast<uint32_t>(vDesctiptorWrites.size()), vDesctiptorWrites.data(), 0, VK_NULL_HANDLE);
}

void ArrakisPhotonTracerVulkan::SetUpVulkan(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags)
{
    CreateDescriptorSetLayout();
    CreateDescriptorPool();
    CreateDescriptorSet();
    CreateBuffers();
    CreateBufferMemory(aMemoryFlags);
    WriteDescriptorSet();
    CreatePipelineLayout();
    CreateShaderStage();
    CreatePipeline();
    CreateCommandPool();
    vkGetDeviceQueue(mRenderContext->mDevice, mRenderContext->mComputeQueueFamily, 0, &mComputeQueue);
}

void ArrakisPhotonTracerVulkan::CreateBufferMemory(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags)
{
    VkResult U_ASSERT_ONLY vResult;

    VkMemoryRequirements vEmissionParamBufferMemReqs, vPhotonBufferMemReqs, vLightSourceMemReqs;
    vkGetBufferMemoryRequirements(mDevice, mEmissionParamBuffer, &vEmissionParamBufferMemReqs);
    vkGetBufferMemoryRequirements(mDevice, mPhotonBuffer, &vPhotonBufferMemReqs);
    vkGetBufferMemoryRequirements(mDevice, mLightSourceBuffer, &vLightSourceMemReqs);

    mEmissionParamMemOffset = 0;

    mPhotonMemOffset = vEmissionParamBufferMemReqs.size +
        (vPhotonBufferMemReqs.alignment - (vEmissionParamBufferMemReqs.size % vPhotonBufferMemReqs.alignment));

    mLightSourceMemOffset = vPhotonBufferMemReqs.size +
        (vLightSourceMemReqs.alignment - (vPhotonBufferMemReqs.size % vLightSourceMemReqs.alignment));

    VkMemoryAllocateInfo vMemoryInfo = {};
    vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    vMemoryInfo.allocationSize = mLightSourceMemOffset + vLightSourceMemReqs.size;

    bool vMemoryFound = false;

    uint32_t vMemoryTypes = (vEmissionParamBufferMemReqs.memoryTypeBits & vPhotonBufferMemReqs.memoryTypeBits & vLightSourceMemReqs.memoryTypeBits);
    for (uint32_t vIndex = 0; vIndex < aMemoryFlags.size(); vIndex++) {
        if ((vMemoryTypes & (1 << vIndex)) &&
            (aMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) &&
            (aMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) {
            vMemoryFound = true;
            vMemoryInfo.memoryTypeIndex = vIndex;
            break;
        }
    }
    assert(vMemoryFound);

    vResult = vkAllocateMemory(mDevice, &vMemoryInfo, nullptr, &mMemory);
    assert(vResult == VK_SUCCESS);

    vResult = vkBindBufferMemory(mDevice, mEmissionParamBuffer, mMemory, mEmissionParamMemOffset);
    assert(vResult == VK_SUCCESS);

    vResult = vkBindBufferMemory(mDevice, mPhotonBuffer, mMemory, mPhotonMemOffset);
    assert(vResult == VK_SUCCESS);

    vResult = vkBindBufferMemory(mDevice, mLightSourceBuffer, mMemory, mLightSourceMemOffset);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateBuffers()
{
    VkResult U_ASSERT_ONLY vResult;


    mEmissionParamSize = sizeof(ArrakisPhotonTracer::EmissionParameters);

    VkBufferCreateInfo vBufferInfo = {};
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vBufferInfo.size = mEmissionParamSize;
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    vResult = vkCreateBuffer(mDevice, &vBufferInfo, nullptr, &mEmissionParamBuffer);
    assert(vResult == VK_SUCCESS);


    mPhotonSize = sizeof(ArrakisPhotonTracer::EmissionData) * mMaxPhotonCount;

    vBufferInfo = {};
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vBufferInfo.size = mPhotonSize;
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    vResult = vkCreateBuffer(mDevice, &vBufferInfo, nullptr, &mPhotonBuffer);
    assert(vResult == VK_SUCCESS);

    mLightSourceSize = mLightManager.GetBufferSize();

    vBufferInfo = {};
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vBufferInfo.size = mLightSourceSize;
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    vResult = vkCreateBuffer(mDevice, &vBufferInfo, nullptr, &mLightSourceBuffer);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorSet()
{
    VkResult U_ASSERT_ONLY vResult;

    VkDescriptorSetAllocateInfo vSetInfo = {};
    vSetInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    vSetInfo.descriptorPool = mDescriptorPool;
    vSetInfo.descriptorSetCount = 1;
    vSetInfo.pSetLayouts = &mDescriptorSetLayout;

    vResult = vkAllocateDescriptorSets(mDevice, &vSetInfo, &mDescriptorSet);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorPool()
{
    VkResult U_ASSERT_ONLY vResult;

    VkDescriptorPoolSize vDescriptorPoolSize = {};
    vDescriptorPoolSize.type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    vDescriptorPoolSize.descriptorCount = NUM_BLOCKS;

    VkDescriptorPoolCreateInfo vDescriptorPoolInfo = {};
    vDescriptorPoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    vDescriptorPoolInfo.maxSets = NUM_BLOCKS;
    vDescriptorPoolInfo.poolSizeCount = 1;
    vDescriptorPoolInfo.pPoolSizes = &vDescriptorPoolSize;

    vResult = vkCreateDescriptorPool(mDevice, &vDescriptorPoolInfo, nullptr, &mDescriptorPool);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorSetLayout()
{
     VkResult U_ASSERT_ONLY vResult;

    VkDescriptorSetLayoutBinding vEmissionParamLayoutBindings = {};
    vEmissionParamLayoutBindings.binding = 0;
    vEmissionParamLayoutBindings.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    vEmissionParamLayoutBindings.descriptorCount = 1;
    vEmissionParamLayoutBindings.stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;

    VkDescriptorSetLayoutBinding vLayoutBindings = {};
    vLayoutBindings.binding = 1;
    vLayoutBindings.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    vLayoutBindings.descriptorCount = 1;
    vLayoutBindings.stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;

    VkDescriptorSetLayoutBinding vLayoutBindings_Light = {};
    vLayoutBindings_Light.binding = 2;
    vLayoutBindings_Light.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    vLayoutBindings_Light.descriptorCount = 1;
    vLayoutBindings_Light.stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;

    std::vector<VkDescriptorSetLayoutBinding> bidings = {vEmissionParamLayoutBindings, vLayoutBindings, vLayoutBindings_Light};

    VkDescriptorSetLayoutCreateInfo vLayoutInfo = {};
    vLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    vLayoutInfo.bindingCount = bidings.size();
    vLayoutInfo.pBindings = bidings.data();

    vResult = vkCreateDescriptorSetLayout(mDevice, &vLayoutInfo, nullptr, &mDescriptorSetLayout);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateCommandPool() {
    VkCommandPoolCreateInfo vPoolInfo = {};
    vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    vPoolInfo.queueFamilyIndex = mRenderContext->mComputeQueueFamily;

    VkResult vResult = vkCreateCommandPool(mDevice, &vPoolInfo, nullptr, &mCommandPool);
    assert(vResult == VK_SUCCESS);
}


void ArrakisPhotonTracerVulkan::CreatePipelineLayout()
{
    VkResult U_ASSERT_ONLY vResult;

    VkPipelineLayoutCreateInfo vPipelineLayoutInfo = {};
    vPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    vPipelineLayoutInfo.setLayoutCount = 1;
    vPipelineLayoutInfo.pSetLayouts = &mDescriptorSetLayout;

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
    //Destroy vulkan objects
}