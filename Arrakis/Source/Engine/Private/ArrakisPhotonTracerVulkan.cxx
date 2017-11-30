#include "ArrakisPhotonTracerVulkan.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

ArrakisPhotonTracerVulkan::ArrakisPhotonTracerVulkan(const ArrakisLightManager &aLightManager, uint32_t aMaxPhotonCount, bool aVolumeOnly, VkDevice &aDevice, ArrakisRenderContextVulkan::tPtr aRenderContext, const std::vector<VkMemoryPropertyFlags> *aMemoryFlags, VkBuffer aVolumeBuffer) : 
    ArrakisPhotonTracer(aLightManager, aMaxPhotonCount, aVolumeOnly),
    mDevice(aDevice),
    mShaderManager(std::make_shared<ArrakisShaderManagerVulkan>()),
    mRenderContext(aRenderContext),
    mVolumeBuffer(aVolumeBuffer)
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



    /*VkResult U_ASSERT_ONLY vResult;

    std::vector<ArrakisPhotonTracer::EmissionData> vBuffer(vOffset);
    ArrakisPhotonTracer::EmissionData *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mPhotonMemOffset, mPhotonSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    for (int i = 0; i < vOffset; ++i) {
        vBuffer[i] = *vBufferData;
        vBufferData++;
    }


    vkUnmapMemory(mDevice, mMemory);*/
}

void ArrakisPhotonTracerVulkan::TracePhotons(uint32_t aNumPhotons)
{
    RunCumputeShader(mTracePipeline, mTracePipelineLayout, mTraceDescriptorSet, aNumPhotons, 1, 1, NUM_BLOCKS_TRACE);

    VkResult U_ASSERT_ONLY vResult;

    std::vector<ArrakisPhotonTracer::TraceData> vBuffer(aNumPhotons);
    ArrakisPhotonTracer::TraceData *vBufferData;
    vResult = vkMapMemory(mDevice, mMemory, mTraceMemOffset, mTraceSize, 0, reinterpret_cast<void **>(&vBufferData));
    assert(vResult == VK_SUCCESS);

    for (int i = 0; i < aNumPhotons; ++i) {
        vBuffer[i] = *vBufferData;
        vBufferData++;
    }


    vkUnmapMemory(mDevice, mMemory);
}

void ArrakisPhotonTracerVulkan::ComputeEmission(uint32_t aOffset, uint32_t aCount, uint32_t aLightIndex)
{

    WritemEmissionParameters(EmissionParameters(aOffset, aCount, aLightIndex));

    RunCumputeShader(mEmitPipeline, mEmitPipelineLayout, mEmitDescriptorSet, aCount, 1, 1, NUM_BLOCKS_EMIT);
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

void ArrakisPhotonTracerVulkan::WriteDescriptorSet()
{
    std::vector<VkDescriptorBufferInfo> vDescriptorBufferInfo(NUM_BLOCKS_EMIT + NUM_BLOCKS_TRACE);
    std::vector<VkWriteDescriptorSet> vDesctiptorWrites(NUM_BLOCKS_EMIT + NUM_BLOCKS_TRACE);

    uint32_t vIndex = 0;
    MakeDescriptorWriteInfo(0, mEmissionParamBuffer, mEmitDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(1, mPhotonBuffer, mEmitDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(2, mLightSourceBuffer, mEmitDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(0, mPhotonBuffer, mTraceDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(1, mVolumeBuffer, mTraceDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;
    MakeDescriptorWriteInfo(2, mTraceBuffer, mTraceDescriptorSet, vDescriptorBufferInfo[vIndex], vDesctiptorWrites[vIndex]); vIndex++;

    vkUpdateDescriptorSets(mDevice, static_cast<uint32_t>(vDesctiptorWrites.size()), vDesctiptorWrites.data(), 0, VK_NULL_HANDLE);
}

void ArrakisPhotonTracerVulkan::SetUpVulkan(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags)
{
    CreateDescriptorSetLayouts();
    CreateDescriptorPool();
    CreateDescriptorSets();
    CreateBuffers();
    CreateBufferMemories(aMemoryFlags);
    WriteDescriptorSet();
    CreatePipelineLayouts();
    CreateShaderStages();
    CreatePipelines();
    CreateCommandPool();
    vkGetDeviceQueue(mRenderContext->mDevice, mRenderContext->mComputeQueueFamily, 0, &mComputeQueue);
}

void ArrakisPhotonTracerVulkan::CreateBufferMemories(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags)
{
    CreateBufferMemory(aMemoryFlags, 
        {mEmissionParamBuffer, mPhotonBuffer, mLightSourceBuffer, mTraceBuffer},
        {&mEmissionParamMemOffset, &mPhotonMemOffset, &mLightSourceMemOffset, &mTraceMemOffset}
    );
}

void ArrakisPhotonTracerVulkan::CreateBuffers()
{
    mEmissionParamSize = sizeof(ArrakisPhotonTracer::EmissionParameters);
    CreateBuffer(mEmissionParamBuffer, mEmissionParamSize);
    mPhotonSize = sizeof(ArrakisPhotonTracer::EmissionData) * mMaxPhotonCount;
    CreateBuffer(mPhotonBuffer, mPhotonSize);
    mLightSourceSize = mLightManager.GetBufferSize();
    CreateBuffer(mLightSourceBuffer, mLightSourceSize);
    mTraceSize = sizeof(ArrakisPhotonTracer::TraceData) * mMaxPhotonCount;
    CreateBuffer(mTraceBuffer, mTraceSize);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorSets()
{
    CreateDescriptorSet(mEmitDescriptorSet, mEmitDescriptorSetLayout, 1);
    CreateDescriptorSet(mTraceDescriptorSet, mTraceDescriptorSetLayout, 1);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorSetLayouts()
{
    CreateDescriptorSetLayout(mEmitDescriptorSetLayout, {1,1,1});
    CreateDescriptorSetLayout(mTraceDescriptorSetLayout, {1,1,1});
}

void ArrakisPhotonTracerVulkan::CreatePipelineLayouts()
{
    CreatePipelineLayout(mEmitPipelineLayout, {mEmitDescriptorSetLayout});
    CreatePipelineLayout(mTracePipelineLayout, {mTraceDescriptorSetLayout});
}

void ArrakisPhotonTracerVulkan::CreatePipelines()
{
    CreatePipeline(mEmitPipeline, mEmitPipelineLayout, mEmitShaderStage);
    CreatePipeline(mTracePipeline, mTracePipelineLayout, mTraceShaderStage);
}

void ArrakisPhotonTracerVulkan::CreateShaderStages()
{
    CreateShaderStage("D:/Arrakis/Arrakis/Shaders/photonemission.comp", mEmitShaderStage);
    CreateShaderStage("D:/Arrakis/Arrakis/Shaders/photontracer.comp", mTraceShaderStage);
}

void ArrakisPhotonTracerVulkan::CreateShaderStage(std::string aEmissionShader, VkPipelineShaderStageCreateInfo &aShaderStage)
{
	mShaderManager->Compile(aEmissionShader, aShaderStage, mDevice);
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

void ArrakisPhotonTracerVulkan::CreateBufferMemory(const std::vector<VkMemoryPropertyFlags>& aMemoryFlags, const std::vector<VkBuffer> &aBuffers, const std::vector<VkDeviceSize*> &aOffsets)
{
    VkResult U_ASSERT_ONLY vResult;


    std::vector<VkMemoryRequirements> vMemReqs(aBuffers.size());
    for (uint32_t i = 0; i < aBuffers.size(); ++i) {
        vkGetBufferMemoryRequirements(mDevice, aBuffers[i], &vMemReqs[i]);    
    }

    *aOffsets[0] = 0;
    for (uint32_t i = 1; i < aOffsets.size(); ++i) {
        *aOffsets[i] = *aOffsets[i-1] + vMemReqs[i-1].size + (vMemReqs[i].alignment - (vMemReqs[i-1].size % vMemReqs[i].alignment));
    }

    VkMemoryAllocateInfo vMemoryInfo = {};
    vMemoryInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    vMemoryInfo.allocationSize = *aOffsets[aOffsets.size()-1] + vMemReqs[vMemReqs.size()-1].size;

    bool vMemoryFound = false;

    uint32_t vMemoryTypes = vMemReqs[0].memoryTypeBits;
    for (uint32_t i = 1; i < vMemReqs.size(); ++i) vMemoryTypes &= vMemReqs[i].memoryTypeBits;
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

    for (uint32_t i = 0; i < aBuffers.size(); ++i) {
        vResult = vkBindBufferMemory(mDevice, aBuffers[i], mMemory, *aOffsets[i]);
        assert(vResult == VK_SUCCESS);
    }
}

void ArrakisPhotonTracerVulkan::CreateBuffer(VkBuffer &aBuffer, VkDeviceSize aSize)
{
    VkResult U_ASSERT_ONLY vResult;

    VkBufferCreateInfo vBufferInfo = {};
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vBufferInfo.size = aSize;
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    vResult = vkCreateBuffer(mDevice, &vBufferInfo, nullptr, &aBuffer);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorSet(VkDescriptorSet &aDescriptorSet, VkDescriptorSetLayout &aDescriptorSetLayout, uint32_t aDescriptorScount)
{
    VkResult U_ASSERT_ONLY vResult;

    VkDescriptorSetAllocateInfo vSetInfo = {};
    vSetInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    vSetInfo.descriptorPool = mDescriptorPool;
    vSetInfo.descriptorSetCount = aDescriptorScount;
    vSetInfo.pSetLayouts = &aDescriptorSetLayout;

    vResult = vkAllocateDescriptorSets(mDevice, &vSetInfo, &aDescriptorSet);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorPool()
{
    VkResult U_ASSERT_ONLY vResult;

    VkDescriptorPoolSize vDescriptorPoolSize = {};
    vDescriptorPoolSize.type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    vDescriptorPoolSize.descriptorCount = NUM_BLOCKS_EMIT+NUM_BLOCKS_TRACE;

    VkDescriptorPoolCreateInfo vDescriptorPoolInfo = {};
    vDescriptorPoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    vDescriptorPoolInfo.maxSets = NUM_BLOCKS_EMIT+NUM_BLOCKS_TRACE;
    vDescriptorPoolInfo.poolSizeCount = 1;
    vDescriptorPoolInfo.pPoolSizes = &vDescriptorPoolSize;

    vResult = vkCreateDescriptorPool(mDevice, &vDescriptorPoolInfo, nullptr, &mDescriptorPool);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateDescriptorSetLayout(VkDescriptorSetLayout &aDescriptorSetLayout, const std::vector<uint32_t> &aDescriptorCounts)
{
     VkResult U_ASSERT_ONLY vResult;

    std::vector<VkDescriptorSetLayoutBinding> vBidings(aDescriptorCounts.size());
    for (uint32_t i = 0; i < aDescriptorCounts.size(); ++i) {
        VkDescriptorSetLayoutBinding &vLayoutBindings = vBidings[i];
        vLayoutBindings.binding = i;
        vLayoutBindings.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vLayoutBindings.descriptorCount = aDescriptorCounts[i];
        vLayoutBindings.stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
    }


    VkDescriptorSetLayoutCreateInfo vLayoutInfo = {};
    vLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    vLayoutInfo.bindingCount = vBidings.size();
    vLayoutInfo.pBindings = vBidings.data();

    vResult = vkCreateDescriptorSetLayout(mDevice, &vLayoutInfo, nullptr, &aDescriptorSetLayout);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreateCommandPool() {
    VkCommandPoolCreateInfo vPoolInfo = {};
    vPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    vPoolInfo.queueFamilyIndex = mRenderContext->mComputeQueueFamily;

    VkResult vResult = vkCreateCommandPool(mDevice, &vPoolInfo, nullptr, &mCommandPool);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreatePipelineLayout(VkPipelineLayout &aPipelineLayout, const std::vector<VkDescriptorSetLayout> &aDescriptorSetLayouts)
{
    VkResult U_ASSERT_ONLY vResult;

    VkPipelineLayoutCreateInfo vPipelineLayoutInfo = {};
    vPipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    vPipelineLayoutInfo.setLayoutCount = aDescriptorSetLayouts.size();
    vPipelineLayoutInfo.pSetLayouts = aDescriptorSetLayouts.data();

    vResult = vkCreatePipelineLayout(mDevice, &vPipelineLayoutInfo, nullptr , &aPipelineLayout);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::CreatePipeline(VkPipeline &aPipeline, VkPipelineLayout &aPipelineLayout, VkPipelineShaderStageCreateInfo &aShaderStage)
{
    VkResult U_ASSERT_ONLY vResult;

    VkComputePipelineCreateInfo vPipelineInfo = {};
    vPipelineInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    vPipelineInfo.stage = aShaderStage;
    vPipelineInfo.layout = aPipelineLayout;

    vResult = vkCreateComputePipelines(mDevice, VK_NULL_HANDLE, 1, &vPipelineInfo, VK_NULL_HANDLE, &aPipeline);
    assert(vResult == VK_SUCCESS);
}

void ArrakisPhotonTracerVulkan::RunCumputeShader(VkPipeline &aPipeline, VkPipelineLayout &aPipelineLayout, VkDescriptorSet &aDescriptorSet, uint32_t aWorkgroupX, uint32_t aWorkgroupY, uint32_t aWorkgroupZ, uint32_t aNumblocks)
{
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

    vkCmdBindPipeline(vCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, aPipeline);

    std::vector<uint32_t> vDynamicOffsets(aNumblocks, 0);

    vkCmdBindDescriptorSets(vCommandBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, aPipelineLayout, 0, 1, &aDescriptorSet, vDynamicOffsets.size(), vDynamicOffsets.data());

	vkCmdDispatch(vCommandBuffer, aWorkgroupX, aWorkgroupY, aWorkgroupZ);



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

ArrakisPhotonTracerVulkan::~ArrakisPhotonTracerVulkan()
{
    //Destroy vulkan objects
}