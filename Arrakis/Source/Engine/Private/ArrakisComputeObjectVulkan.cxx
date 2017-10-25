#include "ArrakisComputeObjectVulkan.h"
#include "ArrakisComputePrimitiveVulkan.h"
#include "ArrakisShaderManagerVulkan.h"

#include <cassert> //leave me alone
#include <numeric>

#include "ArrakisEntityTable.h"
#include "ArrakisEntity.h"
#include "ArrakisComponent.h"

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif


ArrakisComputeObjectVulkan::ComputeData::ComputeData()
{
	
}

ArrakisComputeObjectVulkan::ComputeData::ComputeData(uint32_t aSize) : mBuffer(aSize), mFence(aSize)
{
	
}

ArrakisComputeObjectVulkan::ArrakisComputeObjectVulkan(ArrakisRenderInfo::tPtr aInfoPtr, ArrakisRenderContextVulkan::tPtr aContextPtr) :
	mRenderInfo(aInfoPtr), mRenderContext(aContextPtr), mPrimitive(), mComputeData(5)
{
	mShaderStageCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	mShaderStageCreateInfo.stage = VK_SHADER_STAGE_COMPUTE_BIT;
}

void ArrakisComputeObjectVulkan::Init()
{
	CreateDescriptorPool();
	CreateDescriptorSetLayout();

	AllocateResources();
	CreateDescriptorSets();	

	CreatePipeline();

	CreateCommmandBuffers();
	UploadData();
}

void ArrakisComputeObjectVulkan::CreateDescriptorPool() //PASS
{
	VkResult U_ASSERT_ONLY vResult;

	std::array<VkDescriptorPoolSize, 1> vPoolSizes =
	{
		VkDescriptorPoolSize{ VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 3 },		
	};

	VkDescriptorPoolCreateInfo vDescriptorPoolInfo = {};
	vDescriptorPoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	vDescriptorPoolInfo.pNext = nullptr;
	vDescriptorPoolInfo.poolSizeCount = vPoolSizes.size();
	vDescriptorPoolInfo.pPoolSizes = vPoolSizes.data();
	vDescriptorPoolInfo.maxSets = 3;
		

    vResult = vkCreateDescriptorPool(mRenderContext->mDevice, &vDescriptorPoolInfo, nullptr, &mDescriptorPool);
	assert(vResult == VK_SUCCESS);

}

void ArrakisComputeObjectVulkan::CreateDescriptorSetLayout() //PASS
{
	VkResult U_ASSERT_ONLY vResult;

	std::array<VkDescriptorSetLayoutBinding, 3> vBindings = {};

	vBindings[0].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
	vBindings[0].stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
	vBindings[0].binding = 0;
	vBindings[0].descriptorCount = 1;

	vBindings[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
	vBindings[1].stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
	vBindings[1].binding = 1;
	vBindings[1].descriptorCount = 1;

	vBindings[2].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
	vBindings[2].stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
	vBindings[2].binding = 2;
	vBindings[2].descriptorCount = 1;

	VkDescriptorSetLayoutCreateInfo vDescriptorSetLayout = {};

	vDescriptorSetLayout.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
	vDescriptorSetLayout.flags = 0;
	vDescriptorSetLayout.pBindings = vBindings.data();
	vDescriptorSetLayout.bindingCount = vBindings.size();
	vDescriptorSetLayout.pNext = nullptr;

	vResult = vkCreateDescriptorSetLayout(mRenderContext->mDevice, &vDescriptorSetLayout, nullptr, &mRenderContext->mComputeDescSetLayout);
	assert(vResult == VK_SUCCESS);
}

void ArrakisComputeObjectVulkan::CreateDescriptorSets() //FAIL
{
	VkResult U_ASSERT_ONLY vResult;

	VkDescriptorSetAllocateInfo vAllocInfo = {};
	vAllocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	vAllocInfo.pNext = nullptr;
	vAllocInfo.descriptorPool = mDescriptorPool;
	vAllocInfo.descriptorSetCount = 1;
	vAllocInfo.pSetLayouts = &mRenderContext->mComputeDescSetLayout;

	VkDescriptorSet& vDescriptorSet = mComputeData.mDescriptorSet;
	vResult = vkAllocateDescriptorSets(mRenderContext->mDevice, &vAllocInfo, &vDescriptorSet);	
	assert(vResult == VK_SUCCESS);

	std::array<VkWriteDescriptorSet, 3> vDescriptorSetWrites = {};
	std::array<VkDescriptorBufferInfo, 3> vDescriptorBufferInfo = {};

	vDescriptorBufferInfo[0].buffer = mComputeData.mBuffer[0];
	vDescriptorBufferInfo[0].offset = 0;
	vDescriptorBufferInfo[0].range = VK_WHOLE_SIZE;

	vDescriptorSetWrites[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	vDescriptorSetWrites[0].pNext = nullptr;
	vDescriptorSetWrites[0].dstSet = vDescriptorSet;
	vDescriptorSetWrites[0].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
	vDescriptorSetWrites[0].descriptorCount = 1;
	vDescriptorSetWrites[0].pBufferInfo = &vDescriptorBufferInfo[0];
	vDescriptorSetWrites[0].dstBinding = 0;

	
	vDescriptorBufferInfo[1].buffer = mComputeData.mBuffer[1];
	vDescriptorBufferInfo[1].offset = 0;
	vDescriptorBufferInfo[1].range = VK_WHOLE_SIZE;

	vDescriptorSetWrites[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	vDescriptorSetWrites[1].pNext = nullptr;
	vDescriptorSetWrites[1].dstSet = vDescriptorSet;
	vDescriptorSetWrites[1].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
	vDescriptorSetWrites[1].descriptorCount = 1;
	vDescriptorSetWrites[1].pBufferInfo = &vDescriptorBufferInfo[1];
	vDescriptorSetWrites[1].dstBinding = 1;


	vDescriptorBufferInfo[2].buffer = mComputeData.mBuffer[2];
	vDescriptorBufferInfo[2].offset = 0;
	vDescriptorBufferInfo[2].range = VK_WHOLE_SIZE;

	vDescriptorSetWrites[2].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
	vDescriptorSetWrites[2].pNext = nullptr;
	vDescriptorSetWrites[2].dstSet = vDescriptorSet;
	vDescriptorSetWrites[2].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
	vDescriptorSetWrites[2].descriptorCount = 1;
	vDescriptorSetWrites[2].pBufferInfo = &vDescriptorBufferInfo[2];
	vDescriptorSetWrites[2].dstBinding = 2;

	vkUpdateDescriptorSets(mRenderContext->mDevice, static_cast<uint32_t>(vDescriptorSetWrites.size()), vDescriptorSetWrites.data(), 0, nullptr);
}

void ArrakisComputeObjectVulkan::CreateCommmandBuffers()
{	
	VkResult U_ASSERT_ONLY vResult;

	VkCommandPoolCreateInfo vCommandPoolCreateInfo = {};
	vCommandPoolCreateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
	vCommandPoolCreateInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
	vCommandPoolCreateInfo.pNext = 0;
	vCommandPoolCreateInfo.queueFamilyIndex = mRenderContext->mComputeQueueFamily;

	vResult = vkCreateCommandPool(mRenderContext->mDevice, &vCommandPoolCreateInfo, 0, &mCommandPool);
	assert(vResult == VK_SUCCESS);
    
    //creating transfer command pool

    vCommandPoolCreateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    vCommandPoolCreateInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    vCommandPoolCreateInfo.pNext = 0;
    vCommandPoolCreateInfo.queueFamilyIndex = mRenderContext->mTransferQueueFamily;

    vResult = vkCreateCommandPool(mRenderContext->mDevice, &vCommandPoolCreateInfo, 0, &mTransferCmdPool);
    assert(vResult == VK_SUCCESS);


	VkCommandBufferAllocateInfo vCommandBufferAllocateInfo = {};
	vCommandBufferAllocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
	vCommandBufferAllocateInfo.pNext = 0;
	vCommandBufferAllocateInfo.commandBufferCount = 1;
	vCommandBufferAllocateInfo.commandPool = mCommandPool;
	vCommandBufferAllocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;

	vResult = vkAllocateCommandBuffers(mRenderContext->mDevice, &vCommandBufferAllocateInfo, &mCmdBuffer);
	assert(vResult == VK_SUCCESS);

    //create transfer command buffer 
   
    vCommandBufferAllocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    vCommandBufferAllocateInfo.pNext = 0;
    vCommandBufferAllocateInfo.commandBufferCount = 1;
    vCommandBufferAllocateInfo.commandPool = mTransferCmdPool;
    vCommandBufferAllocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;

    vResult = vkAllocateCommandBuffers(mRenderContext->mDevice, &vCommandBufferAllocateInfo, &mTransferBuffer);
    assert(vResult == VK_SUCCESS);
}

void ArrakisComputeObjectVulkan::AllocateResources()// TODO : Clean up memorytypeindex corruption
{

    for(unsigned int i = 0; i < 3 ; ++i)
    {        
        mPrimitive.AllocateResources(mRenderContext->mDevice, mRenderContext->mMemoryFlags, mComputeData.mBuffer[i], VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
        mPrimitive.BindBufferMemory(mRenderContext->mDevice, mComputeData.mBuffer[i]);
    }

	//for (auto& vBuffer : mComputeData.mBuffer) {
	//	mPrimitive.AllocateResources(mRenderContext->mDevice, mRenderContext->mMemoryFlags, vBuffer, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT);
	//	mPrimitive.BindBufferMemory(mRenderContext->mDevice, vBuffer);
	//}

    std::array<uint32_t, 2> vQueueFamilies = { mRenderContext->mComputeQueueFamily, mRenderContext->mTransferQueueFamily };

    //create stagin buffer
    VkBufferCreateInfo vBufferInfo = {};
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    vBufferInfo.sharingMode = VK_SHARING_MODE_CONCURRENT; //LATER CHANGE IT FOR USAGE FOR RENDERING QUEUES
    vBufferInfo.pQueueFamilyIndices = vQueueFamilies.data();
    vBufferInfo.queueFamilyIndexCount = 2;
    vBufferInfo.size = 1024 * 1024 * 10; //later change size and make it more clever
    
    
    const uint32_t vMemoryTypeIndex = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

    mPrimitive.AllocateResources(mRenderContext->mDevice, mRenderContext->mMemoryFlags, mComputeData.mBuffer[3], vBufferInfo, vMemoryTypeIndex);
    mPrimitive.BindBufferMemory(mRenderContext->mDevice, mComputeData.mBuffer[3]);

    //creating device local memory    
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;    
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
    vBufferInfo.sharingMode = VK_SHARING_MODE_CONCURRENT; //LATER CHANGE IT FOR USAGE FOR RENDERING QUEUES
    vBufferInfo.pQueueFamilyIndices = vQueueFamilies.data();
    vBufferInfo.queueFamilyIndexCount = 2;
    vBufferInfo.size = 1024 * 1024 * 10;


    const uint32_t vMemoryTypeIndexLocal = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    mPrimitive.AllocateResources(mRenderContext->mDevice, mRenderContext->mMemoryFlags, mComputeData.mBuffer[4], vBufferInfo, vMemoryTypeIndex);
    mPrimitive.BindBufferMemory(mRenderContext->mDevice, mComputeData.mBuffer[4]);
}

void ArrakisComputeObjectVulkan::CreatePipeline()
{
	VkResult U_ASSERT_ONLY vResult;

	VkPipelineLayoutCreateInfo vPipelineCreateInfo = {};
	vPipelineCreateInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	vPipelineCreateInfo.pSetLayouts = &mRenderContext->mComputeDescSetLayout;
	vPipelineCreateInfo.setLayoutCount = 1; //hard-coded
	vPipelineCreateInfo.pNext = nullptr;

	vResult = vkCreatePipelineLayout(mRenderContext->mDevice, &vPipelineCreateInfo, nullptr, &mRenderContext->mComputePipelineLayout);
	assert(vResult == VK_SUCCESS);

	CompileShaders();

	VkComputePipelineCreateInfo vComputePipelineCreateInfo = {};
	vComputePipelineCreateInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
	vComputePipelineCreateInfo.layout = mRenderContext->mComputePipelineLayout;	
	vComputePipelineCreateInfo.stage = mShaderStageCreateInfo;
	vComputePipelineCreateInfo.flags = 0;

	vResult = vkCreateComputePipelines(mRenderContext->mDevice, 0, 1, &vComputePipelineCreateInfo, nullptr, &mPipeline);
	assert(vResult == VK_SUCCESS);	
}

void ArrakisComputeObjectVulkan::CompileShaders()
{	
	ArrakisShaderManagerVulkan vManager;
	vManager.Compile("D:/Adam/ArrakisRenderer/Arrakis/ArrakisRenderer/foo.comp", mShaderStageCreateInfo, mRenderContext->mDevice);	
}

void ArrakisComputeObjectVulkan::Dispatch() const
{

	VkResult U_ASSERT_ONLY vResult;
    
	vResult = vkQueueWaitIdle(mRenderContext->mComputeQueue);
	assert(vResult == VK_SUCCESS);

	VkCommandBufferBeginInfo vCmdBufferInfo = {};
	vCmdBufferInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
	vCmdBufferInfo.pNext = nullptr;
	vCmdBufferInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
	vCmdBufferInfo.pInheritanceInfo = nullptr;

	vResult = vkBeginCommandBuffer(mCmdBuffer, &vCmdBufferInfo);
	assert(vResult == VK_SUCCESS);

	vkCmdBindPipeline(mCmdBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, mPipeline);

	const VkDescriptorSet& vDescriptorSet = mComputeData.mDescriptorSet;
    vkCmdBindDescriptorSets(mCmdBuffer, VK_PIPELINE_BIND_POINT_COMPUTE, mRenderContext->mComputePipelineLayout, 0, 1, &vDescriptorSet, 0, nullptr); //here it shouyld be a loop

	vkCmdDispatch(mCmdBuffer, 64, 1, 1);

	vResult = vkEndCommandBuffer(mCmdBuffer);
	assert(vResult == VK_SUCCESS);

	VkSubmitInfo vSubmitInfo = {
		VK_STRUCTURE_TYPE_SUBMIT_INFO,
		0,
		0,
		0,
		0,
		1,
		&mCmdBuffer,
		0,
		0
	};

	vResult = vkQueueSubmit(mRenderContext->mComputeQueue, 1, &vSubmitInfo, 0);
	assert(vResult == VK_SUCCESS);

	vResult = vkQueueWaitIdle(mRenderContext->mComputeQueue);
	assert(vResult == VK_SUCCESS);
}

void ArrakisComputeObjectVulkan::UploadData()
{
	constexpr auto vDataSize = 256;	//just to test
	std::array<uint32_t, vDataSize> vRandomData;

	for (auto& vData : vRandomData)
		vData = 1;

	mPrimitive.UploadDataMapped(mRenderContext->mDevice, mComputeData.mBuffer[0], vRandomData.data(), vDataSize);

	/*for (const auto& vData : vRandomData)
		std::cout << vData << std::endl;*/
}

void ArrakisComputeObjectVulkan::DownloadData()
{
	VkResult U_ASSERT_ONLY vResult;

	constexpr auto vDataSize = 256;

	std::array<uint32_t, vDataSize> vDownloadData;
	vDownloadData.fill(0);


	mPrimitive.DownloadData(mRenderContext->mDevice, mComputeData.mBuffer[2], vDownloadData.data(), vDataSize);

	vkResetCommandBuffer(mCmdBuffer, VK_COMMAND_BUFFER_RESET_RELEASE_RESOURCES_BIT); 
}

void ArrakisComputeObjectVulkan::UploadDataQueued()
{
    VkResult U_ASSERT_ONLY vResult;

    //take a look at registered components and upload them 
    std::vector<void*> vDataPtrs;
    std::vector<uint64_t> vSizes;

    const std::vector<ArrakisEntity*>& vEntities = ArrakisEntityTable::GetEntities();
    for(const auto& vEntity : vEntities)
    {
        const std::vector<ArrakisComponent*> vComponents = vEntity->GetRegisteredComponents();
        for (const auto& vComponent : vComponents)
        {
            const std::vector<void*>& vComponentDataPtrs = vComponent->GetDataPtrs();
            const std::vector<uint64_t>& vComponentSizes = vComponent->GetDataSizes();

            vDataPtrs.insert(vDataPtrs.end(), vComponentDataPtrs.begin(), vComponentDataPtrs.end());
            vSizes.insert(vSizes.end(), vComponentSizes.begin(), vComponentSizes.end());
        }          
    }

    //record queue copy instructions
    //Use DMA engine

    uint64_t vOffset = 0;
    for(unsigned int i = 0; i < vDataPtrs.size(); ++i)
    {
        //vkMapMemory(mRenderContext->mDevice, , 0, bufferSize, 0, &data);
        //memcpy(data, vertices.data(), (size_t)bufferSize);
        //vkUnmapMemory(device, stagingBufferMemory);
        mPrimitive.UploadDataMapped(mRenderContext->mDevice, mComputeData.mBuffer[3], vDataPtrs[i], vSizes[i], vOffset);
        vOffset += vSizes[i];
    }
   
    VkCommandBufferBeginInfo vBeginInfo = {};
    vBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    vBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    vResult = vkBeginCommandBuffer(mTransferBuffer, &vBeginInfo);
    assert(vResult == VK_SUCCESS);

    VkBufferCopy vCopyRegion = {};
    vCopyRegion.srcOffset = 0; //later add memory manager here
    vCopyRegion.dstOffset = 0;
    vCopyRegion.size = std::accumulate(vSizes.begin(), vSizes.end(), 0);
    //std::cout << static_cast<uint32_t>(vCopyRegion.size) << std::endl;

    vkCmdCopyBuffer(mTransferBuffer, mComputeData.mBuffer[3], mComputeData.mBuffer[4], 1, &vCopyRegion);
    
    vResult = vkEndCommandBuffer(mTransferBuffer);
    assert(vResult == VK_SUCCESS);

    VkSubmitInfo submitInfo = {};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &mTransferBuffer;

    vResult = vkQueueSubmit(mRenderContext->mTransferQueue, 1, &submitInfo, VK_NULL_HANDLE);
    assert(vResult == VK_SUCCESS);

    vResult = vkQueueWaitIdle(mRenderContext->mTransferQueue);
    assert(vResult == VK_SUCCESS);
    //vkWaitFences rather!! but for now it is good
}

void ArrakisComputeObjectVulkan::UploadDataMapped()
{

}
 