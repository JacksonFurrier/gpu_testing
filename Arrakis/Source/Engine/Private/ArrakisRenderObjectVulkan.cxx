#include <cassert>

#include "ArrakisRenderObjectVulkan.h"
#include "ArrakisFramebuffer.h" //resolve issue
#include "ArrakisFramebuffer.h"
#include "ArrakisShaderParamBlock.h"

#include <glm/gtc/type_ptr.hpp>


#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
#define U_ASSERT_ONLY
#endif

/*
maxMemoryAllocationCount is not omitted
*/

class ArrakisRenderThreadVulkan : public ArrakisRenderThread{
public:
    using mutex = std::mutex;
    using conditionvariable = std::condition_variable;
    using thread = std::thread;

    explicit ArrakisRenderThreadVulkan(const int aIndex, ArrakisRenderObjectVulkan& aRenderObject)
        : mState(threadstate::INIT), mFramebuffer(nullptr), mThreadIndex(aIndex), mRenderObject(aRenderObject)
    {
    }

    uint32_t Run() override
    {
        mState = threadstate::IDLE;
        mThread = std::thread(ThreadLoop, this);

        if (mThread.joinable()){
            return 0;
        }
    }

    void Stop() override
    {
        {
            std::lock_guard<std::mutex> lock(mMutex);
            mState = threadstate::INIT;
        }
        mConditionVariable.notify_one();

        mThread.join();
    }

    void WaitIdle()
    {
        std::unique_lock<std::mutex> vLock(mMutex);
        bool vStarted = (mState != threadstate::INIT);

        if (vStarted)
        {
            mConditionVariable.wait(vLock, [this]{return (mState == threadstate::IDLE); });
        }
    }

    void UpdateSimulation()
    {
        WaitIdle();
        {
            std::lock_guard<std::mutex> vLock(mMutex);

            bool vStarted = (mState != threadstate::INIT);

            mState = threadstate::STEP;

            if (!vStarted) {
                //do smt
                mState = threadstate::INIT;
            }
        }
        mConditionVariable.notify_one();
    }

    void Draw(VkFramebuffer aFrameBuffer)
    {
        WaitIdle();
        {
            std::lock_guard<std::mutex> vLock(mMutex);

            bool vStarted = (mState != threadstate::INIT);

            mFramebuffer = aFrameBuffer;
            mState = threadstate::DRAW;

            if (!vStarted) {
                //do smt
                mState = threadstate::INIT;
            }
        }
        mConditionVariable.notify_one();
    }

    const uint32_t mThreadIndex;//only assignable during creating
private:

    void UpdateLoop()
    {
        while (true) {
            std::unique_lock<std::mutex> vLock(mMutex);

            mConditionVariable.wait(vLock, [this] { return (mState != threadstate::IDLE); });
            if (mState == threadstate::INIT)
            {
                break;
            }

            assert(mState == threadstate::STEP || mState == threadstate::DRAW);
            if (mState == threadstate::STEP)
            {
                mRenderObject.UpdateSimulation(mThreadIndex);
            }
            else
            {
                mRenderObject.Draw(mThreadIndex, mFramebuffer);
            }


            mState = threadstate::IDLE;
            vLock.unlock();
            mConditionVariable.notify_one();
        }
    }

    static void ThreadLoop(ArrakisRenderThreadVulkan* aRenderThread) { aRenderThread->UpdateLoop(); }

    threadstate::STATE mState;
    mutex mMutex;
    conditionvariable mConditionVariable;
    VkFramebuffer mFramebuffer;
    thread mThread;
    ArrakisRenderObjectVulkan& mRenderObject;    
};

class ArrakisRenderThreadPoolVulkan : public ArrakisRenderThreadPool
{
public:
    ArrakisRenderThreadPoolVulkan(ArrakisRenderObjectVulkan& aRenderObject)
        : mThreads(0), mRenderObject(aRenderObject)
    {
    }

    bool Create(const uint32_t aThreadCount) override
    {
        mThreads.resize(aThreadCount);
        for (unsigned int vIndex = 0; vIndex < mThreads.size(); vIndex++)
        {
            mThreads[vIndex] = new ArrakisRenderThreadVulkan(vIndex, mRenderObject);
        }
        return true;
    }

    void Start() override
    {
        for (auto vThread : mThreads)
            vThread->Run();
    }

    void Stop() override
    {
        for (auto vThread : mThreads)
            vThread->Stop();
    }

    void AddWork() override
    {
        for (auto vThread : mThreads)
            vThread->UpdateSimulation();
    }

public:
    void Draw(VkFramebuffer aFrameBuffer)
    {
        for (auto vThread : mThreads)
            vThread->Draw(aFrameBuffer);
    }

    void WaitIdle()
    {
        for (auto vThread : mThreads)
            vThread->WaitIdle();
    }

protected:
    std::vector<ArrakisRenderThreadVulkan*> mThreads;
    ArrakisRenderObjectVulkan& mRenderObject;//this is pretty dodgy and bad->solve it
};


ArrakisRenderObjectVulkan::ArrakisRenderObjectVulkan(const uint32_t aThreadCount, ArrakisRenderInfo::tPtr& aInfoPtr,
                                                     const uint32_t aFramebufferCount, ArrakisRenderContextVulkan::tPtr aRenderContext)
    : mFrameData(aFramebufferCount), mFrameIndex(0), mRenderInfo(aInfoPtr), mRenderContext(aRenderContext),
      mPrimaryCmdBeginInfo(), mUsePushConstants(false), mFrameDataMemory(0), mRenderPassBeginInfo(),
      mPrimaryCmdSubmitInfo(), mRenderingPrimitive(ArrakisRenderingPrimitiveVulkan(ArrakisRenderingPrimitive::PRIMITIVE::PYRAMID)), //error
      mRenderingEntity(), mThreadCount(aThreadCount), mRenderingSimulation(std::thread::hardware_concurrency())
{
    

    mPrimaryCmdBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    mPrimaryCmdBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    mPrimaryCmdSubmitWaitStages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

    mPrimaryCmdSubmitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    mPrimaryCmdSubmitInfo.waitSemaphoreCount = 1;
    mPrimaryCmdSubmitInfo.pWaitDstStageMask = &mPrimaryCmdSubmitWaitStages;
    mPrimaryCmdSubmitInfo.commandBufferCount = 1;
    mPrimaryCmdSubmitInfo.signalSemaphoreCount = 1;

    mRenderingEntity = new ArrakisRenderThreadPoolVulkan(*this);
    mRenderingEntity->Create(aThreadCount); //should be a global static Singleton TODO: Implement it like in the UNREAL engine 

    //mRenderingPrimitive.LoadMeshFromFile();
    //mRenderingPrimitive.FillScreenWithMesh();       //Only a triangle
    //mRenderingPrimitive.LoadCornellBox();
    //mRenderingPrimitive.GenerateBoundingBox(100, true, glm::vec3(0.7f));
    mRenderingPrimitive.SetUpScene();
}

void ArrakisRenderObjectVulkan::AcquireBackBuffer()
{        
    mRenderInfo->AcquireBackBuffer();  //pass down mAcquiredBackbuffer
}

void ArrakisRenderObjectVulkan::AttachRenderPass()
{
    mRenderPassBeginInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
    mRenderPassBeginInfo.renderPass = mRenderContext->mRenderPass;
    mRenderPassBeginInfo.clearValueCount = mRenderContext->mRenderPassClearValues.size();
    mRenderPassBeginInfo.pClearValues = mRenderContext->mRenderPassClearValues.data();
}

void ArrakisRenderObjectVulkan::CreateFrameData()
{
    
    CreateFences(); //create synchronization primitives for the cmd buffers
    CreateCommandBuffers(); //creating worker thread commandbuffers

    if (!mUsePushConstants) {
        CreateBuffers();
        CreateBufferMemory();
        //CreateDescriptorSetLayout();
        CreateDescriptorSets();
    }

    PrepareFrameBuffers();
    AttachRenderPass();

    mFrameDataIndex = 0;
}

void ArrakisRenderObjectVulkan::AllocateMemory()
{
    mRenderingPrimitive.AllocateResources(mRenderContext->mDevice, mRenderContext->mMemoryFlags, mRenderContext);
}

void ArrakisRenderObjectVulkan::Render()
{
    VkResult U_ASSERT_ONLY vResult;

    auto &vData = mFrameData[mFrameIndex];

    vResult = vkWaitForFences(mRenderContext->mDevice, 1, &vData.mFence, true, UINT64_MAX);
    assert(vResult == VK_SUCCESS);
    
    vResult = vkResetFences(mRenderContext->mDevice, 1, &vData.mFence);
    assert(vResult == VK_SUCCESS);

    const ArrakisBackbuffer& vBackbuffer = mRenderContext->mAcquiredBackbuffer;
    
    const uint32_t vFrameIndex = vBackbuffer.mImageIndex;

    mRenderingEntity->Draw(mRenderContext->mFramebuffers[vFrameIndex]);
    
    vResult = vkBeginCommandBuffer(vData.mPrimaryCmd, &mPrimaryCmdBeginInfo);
    assert(vResult == VK_SUCCESS);

    VkBufferMemoryBarrier vBufferBarrier = {};
    vBufferBarrier.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
    vBufferBarrier.srcAccessMask = VK_ACCESS_HOST_WRITE_BIT;
    vBufferBarrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
    vBufferBarrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    vBufferBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    vBufferBarrier.buffer = vData.mBuffer;
    vBufferBarrier.offset = 0;
    vBufferBarrier.size = VK_WHOLE_SIZE;
    vkCmdPipelineBarrier(vData.mPrimaryCmd, VK_PIPELINE_STAGE_HOST_BIT,
                         VK_PIPELINE_STAGE_VERTEX_SHADER_BIT, 0, 0, nullptr, 1, &vBufferBarrier, 0, nullptr);

     //fix me
    mRenderPassBeginInfo.framebuffer = mRenderContext->mFramebuffers[vFrameIndex];
    mRenderPassBeginInfo.renderArea.extent = mRenderContext->mExtent; //coming from ArrakisRenderInfoImpl.h -> fix
    vkCmdBeginRenderPass(vData.mPrimaryCmd, &mRenderPassBeginInfo, VK_SUBPASS_CONTENTS_SECONDARY_COMMAND_BUFFERS);

    // record render pass commands
    
    mRenderingEntity->WaitIdle();
    
    vkCmdExecuteCommands(vData.mPrimaryCmd, static_cast<uint32_t>(vData.mWorkerCmds.size()), vData.mWorkerCmds.data());

    vkCmdEndRenderPass(vData.mPrimaryCmd);
    vResult = vkEndCommandBuffer(vData.mPrimaryCmd);
    assert(vResult == VK_SUCCESS);

    // wait for the image to be owned and signal for render completion
    mPrimaryCmdSubmitInfo.pWaitSemaphores = &vBackbuffer.mAcquireSemaphore;
    mPrimaryCmdSubmitInfo.pCommandBuffers = &vData.mPrimaryCmd;
    mPrimaryCmdSubmitInfo.pSignalSemaphores = &vBackbuffer.mRenderSemaphore;

    vResult = vkQueueSubmit(mRenderContext->mPresentQueue, 1, &mPrimaryCmdSubmitInfo, vData.mFence);
    assert(vResult == VK_SUCCESS);

    mFrameIndex = (mFrameIndex + 1) % mFrameData.size();    
}

void ArrakisRenderObjectVulkan::Present()
{
    Render(); //render into framebuffers!
    mRenderInfo->Present();
}

void ArrakisRenderObjectVulkan::Draw(const uint32_t aThreadIndex, VkFramebuffer aFramebuffer)
{
    
    VkResult U_ASSERT_ONLY vResult;

    auto &vData = mFrameData[mFrameIndex];
    auto vCommandbuffer = vData.mWorkerCmds[aThreadIndex];

    VkCommandBufferInheritanceInfo vInheritInfo = {};
    vInheritInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO;
    vInheritInfo.renderPass = mRenderContext->mRenderPass;
    vInheritInfo.framebuffer = aFramebuffer;

    VkCommandBufferBeginInfo vBeginInfo = {};
    vBeginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    vBeginInfo.flags = VK_COMMAND_BUFFER_USAGE_RENDER_PASS_CONTINUE_BIT;
    vBeginInfo.pInheritanceInfo = &vInheritInfo;

    vResult = vkBeginCommandBuffer(vCommandbuffer, &vBeginInfo);
    assert(vResult == VK_SUCCESS);


    if (aThreadIndex == 0) {                //temporal solution


        vkCmdSetViewport(vCommandbuffer, 0, 1, &mRenderContext->mViewPort);
        vkCmdSetScissor(vCommandbuffer, 0, 1, &mRenderContext->mScissors);

        vkCmdBindPipeline(vCommandbuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, mRenderContext->mPipeline);

        mRenderingPrimitive.BindBuffers(vCommandbuffer);

        auto& vObject = mRenderingSimulation.GetObjects()[aThreadIndex];
        DrawObject(vObject, vData, vCommandbuffer);
    }

    vResult = vkEndCommandBuffer(vCommandbuffer);
    assert(vResult == VK_SUCCESS);
}

void ArrakisRenderObjectVulkan::DrawObject(const ArrakisRenderingSimulation::Object& aObject,
                                           FrameData& aFrameData, VkCommandBuffer aCommandBuffer)
{
    ArrakisCamera& vArrakisCamera = ArrakisCamera::GetInstance();//shared resource

    shaderparams::ArrakisShaderParamBlock* vParams =
        reinterpret_cast<shaderparams::ArrakisShaderParamBlock*>(aFrameData.mBase + aObject.mFrameDataOffset);
    memcpy(vParams->mLightPos, glm::value_ptr(aObject.mLightPos), sizeof(aObject.mLightPos));
    memcpy(vParams->mLightColor, glm::value_ptr(aObject.mLightColor), sizeof(aObject.mLightColor));
    memcpy(vParams->mModel, glm::value_ptr(aObject.mModel), sizeof(aObject.mModel));
    memcpy(vParams->mViewProjection, glm::value_ptr(vArrakisCamera.mViewProjection), sizeof(vArrakisCamera.mViewProjection));
    memcpy(vParams->mCameraPos, glm::value_ptr(vArrakisCamera.mEyePos), sizeof(vArrakisCamera.mEyePos));
    memcpy(vParams->mOptions, glm::value_ptr(vArrakisCamera.mOptions), sizeof(vArrakisCamera.mOptions));
    memcpy(&(vParams->mTransfer), &(vArrakisCamera.mTransfer), sizeof(vArrakisCamera.mTransfer));

    std::array<uint32_t, 7> pDesc = {aObject.mFrameDataOffset, 0, 0, 0, 0, 0, 0};

    vkCmdBindDescriptorSets(aCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS,
                            mRenderContext->mPipelineLayout, 0, 1, &aFrameData.mDescriptorSet, pDesc.size(), pDesc.data());

    mRenderingPrimitive.CommandbufferDraw(aCommandBuffer, mRenderingPrimitive.GetMeshType());
}

void ArrakisRenderObjectVulkan::UpdateSimulation(const uint32_t aThreadIndex)
{
    mRenderingSimulation.Update(aThreadIndex);
}

void ArrakisRenderObjectVulkan::StartThreads() const
{
    mRenderingEntity->Start();
}

void ArrakisRenderObjectVulkan::InitPipeline()
{
    mRenderInfo->InitPipeline(mRenderingPrimitive);
}

void ArrakisRenderObjectVulkan::Simulate()
{
    mRenderingEntity->AddWork();
}

void ArrakisRenderObjectVulkan::CreateFences()
{
    VkResult U_ASSERT_ONLY vResult;

    VkFenceCreateInfo vFenceInfo = {};
    vFenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
    vFenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

    for (auto &vData : mFrameData){
        vResult = vkCreateFence(mRenderContext->mDevice, &vFenceInfo, nullptr, &vData.mFence);
        assert(vResult == VK_SUCCESS);
    }
        
}

void ArrakisRenderObjectVulkan::CreateCommandBuffers() 
{
    VkResult U_ASSERT_ONLY vResult;
    
    VkCommandPoolCreateInfo vCommandPoolInfo = {};
    vCommandPoolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    vCommandPoolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    vCommandPoolInfo.queueFamilyIndex = mRenderContext->mPresentQueueFamily; //inconsistency -> used in Info

    VkCommandBufferAllocateInfo vCmdInfo = {};
    vCmdInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    vCmdInfo.commandBufferCount = static_cast<uint32_t>(mFrameData.size());

    uint32_t vNumberOfThreads = 1; //std::thread::hardware_concurrency();
    //the total method is relying on the values in ArrakisRenderInfoImpl
    std::vector<VkCommandPool> vCommandPools(mThreadCount + 1, VK_NULL_HANDLE); //why is it + 1? check consistency -> now I know

    std::vector<std::vector<VkCommandBuffer>> vCmdVectors(mThreadCount + 1,
                                                          std::vector<VkCommandBuffer>(mFrameData.size(), VK_NULL_HANDLE));

    for (size_t i = 0; i < vCommandPools.size(); i++) {
        auto &vCmdPool = vCommandPools[i];
        auto &vCmds = vCmdVectors[i];

        vResult = vkCreateCommandPool(mRenderContext->mDevice, &vCommandPoolInfo, nullptr, &vCmdPool);
        assert(vResult == VK_SUCCESS);

        vCmdInfo.commandPool = vCmdPool;
        vCmdInfo.level = (vCmdPool == vCommandPools.back()) ? VK_COMMAND_BUFFER_LEVEL_PRIMARY : VK_COMMAND_BUFFER_LEVEL_SECONDARY;

        vResult = vkAllocateCommandBuffers(mRenderContext->mDevice, &vCmdInfo, vCmds.data());
        assert(vResult == VK_SUCCESS);
    }
    
    for (size_t vIndex = 0; vIndex < mFrameData.size(); vIndex++) {
        for (const auto &vCmds : vCmdVectors) {

            if (vCmds == vCmdVectors.back()) {
                mFrameData[vIndex].mPrimaryCmd = vCmds[vIndex];
            }
            else {
                mFrameData[vIndex].mWorkerCmds.push_back(vCmds[vIndex]);
            }
        }
    }

    mPrimaryCommandPool = vCommandPools.back(); //problem initialized int info
    vCommandPools.pop_back();
    mWorkerCommandPools = vCommandPools; //problem initialized in info
}

void ArrakisRenderObjectVulkan::CreateBuffers()
{
    VkResult U_ASSERT_ONLY vResult;

    VkDeviceSize vObjectDataSize = sizeof(shaderparams::ArrakisShaderParamBlock);

    // align object data to device limit
    const VkDeviceSize &vAlignment = mRenderContext->mGPUProperties.limits.minStorageBufferOffsetAlignment;

    if (vObjectDataSize % vAlignment) {
        vObjectDataSize += vAlignment - (vObjectDataSize % vAlignment);
    }
        
    // update simulation <- we dont need it yet    
    mRenderingSimulation.SetFrameDataSize(vObjectDataSize);

    VkBufferCreateInfo vBufferInfo = {};
    vBufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vBufferInfo.size = vObjectDataSize * mRenderingSimulation.GetNumObjects(); //here it is also bad
    vBufferInfo.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    vBufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    for (auto &vData : mFrameData) {
        vResult = vkCreateBuffer(mRenderContext->mDevice, &vBufferInfo, nullptr, &vData.mBuffer);
        assert(vResult == VK_SUCCESS);
    }
        
}

void ArrakisRenderObjectVulkan::CreateBufferMemory()
{
    VkResult U_ASSERT_ONLY vResult;

    VkMemoryRequirements vMemRequirements;
    vkGetBufferMemoryRequirements(mRenderContext->mDevice, mFrameData[0].mBuffer, &vMemRequirements);

    VkDeviceSize vAlignedSize = vMemRequirements.size;
    if (vAlignedSize % vMemRequirements.alignment) {
        vAlignedSize += vMemRequirements.alignment - (vAlignedSize % vMemRequirements.alignment);
    }

    // Allocate Memory
    VkMemoryAllocateInfo vMemInfo = {};
    vMemInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    vMemInfo.allocationSize = vAlignedSize * (mFrameData.size() - 1) + vMemRequirements.size;

    for (uint32_t vIndex = 0; vIndex < mRenderContext->mMemoryFlags.size(); vIndex++) {
        if ((vMemRequirements.memoryTypeBits & (1 << vIndex)) &&
            (mRenderContext->mMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT) &&
            (mRenderContext->mMemoryFlags[vIndex] & VK_MEMORY_PROPERTY_HOST_COHERENT_BIT)) { //this which will be changed in the end

            //Todo is this this guaranteed to exist?
            vMemInfo.memoryTypeIndex = vIndex;
            break;
        }
    }

    vResult = vkAllocateMemory(mRenderContext->mDevice, &vMemInfo, nullptr, &mFrameDataMemory);
    assert(vResult == VK_SUCCESS);

    void* vPtr = nullptr;
    vResult = vkMapMemory(mRenderContext->mDevice, mFrameDataMemory, 0, VK_WHOLE_SIZE, 0, &vPtr);
    assert(vResult == VK_SUCCESS);

    VkDeviceSize vOffset = 0;
    for (auto &vData : mFrameData) {
        vResult = vkBindBufferMemory(mRenderContext->mDevice, vData.mBuffer, mFrameDataMemory, vOffset);
        assert(vResult == VK_SUCCESS);        

        vData.mBase = reinterpret_cast<uint8_t *>(vPtr) + vOffset;
        vOffset += vAlignedSize;
    }
}

//void ArrakisRenderObjectVulkan::CreateDescriptorSetLayout()
//{
//    if (mUsePushConstants) {
//        return;
//    }
//
//    VkResult U_ASSERT_ONLY vResult;
//
//    VkDescriptorSetLayoutBinding vLayoutBinding = {};
//    vLayoutBinding.binding = 0;
//    vLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
//    vLayoutBinding.descriptorCount = 1;
//    vLayoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
//
//    VkDescriptorSetLayoutCreateInfo vLayoutInfo = {};
//    vLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
//    vLayoutInfo.bindingCount = 1;
//    vLayoutInfo.pBindings = &vLayoutBinding;
//
//    vResult = vkCreateDescriptorSetLayout(mRenderContext.mDevice, &vLayoutInfo, nullptr, &mDescriptorSetLayout);
//    assert(vResult == VK_SUCCESS);
//}

void ArrakisRenderObjectVulkan::CreateDescriptorSets()
{
    VkResult U_ASSERT_ONLY vResult;

    const int vBufferCount = 7;

    VkDescriptorPoolSize vDescriptorPoolSize = {};
    vDescriptorPoolSize.type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
    vDescriptorPoolSize.descriptorCount = mFrameData.size()*vBufferCount;

    //std::array<VkDescriptorPoolSize, 2> pools = {vDescriptorPoolSize, vDescriptorPoolSize_Volume};

    VkDescriptorPoolCreateInfo vDescriptorPoolInfo = {};
    vDescriptorPoolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    vDescriptorPoolInfo.maxSets = mFrameData.size()*vBufferCount;
    vDescriptorPoolInfo.poolSizeCount = 1;
    vDescriptorPoolInfo.pPoolSizes = &vDescriptorPoolSize;

    //Create descriptor pool
    vResult = vkCreateDescriptorPool(mRenderContext->mDevice, &vDescriptorPoolInfo, nullptr, &mDescriptorPool);
    assert(vResult == VK_SUCCESS);

    std::vector<VkDescriptorSetLayout> vSetLayouts(mFrameData.size(), mRenderContext->mDescSetLayout);

    VkDescriptorSetAllocateInfo vSetInfo = {};
    vSetInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    vSetInfo.descriptorPool = mDescriptorPool;
    vSetInfo.descriptorSetCount = static_cast<uint32_t>(vSetLayouts.size());
    vSetInfo.pSetLayouts = vSetLayouts.data();

    //Create the descriptor sets
    std::vector<VkDescriptorSet> vDescriptorSets(mFrameData.size(), VK_NULL_HANDLE);

    vResult = vkAllocateDescriptorSets(mRenderContext->mDevice, &vSetInfo, vDescriptorSets.data());
    assert(vResult == VK_SUCCESS);

    std::vector<VkDescriptorBufferInfo> vDescriptorBufferInfo(mFrameData.size() * vBufferCount);
    std::vector<VkWriteDescriptorSet> vDesctiptorWrites(mFrameData.size() * vBufferCount);

    for (size_t vIndex = 0; vIndex < mFrameData.size(); vIndex++) {
        auto &vData = mFrameData[vIndex];
        vData.mDescriptorSet = vDescriptorSets[vIndex];

        VkDescriptorBufferInfo vDescriptorBuffer = {};
        vDescriptorBuffer.buffer = vData.mBuffer;
        vDescriptorBuffer.offset = 0;
        vDescriptorBuffer.range = VK_WHOLE_SIZE;
        vDescriptorBufferInfo[vIndex*vBufferCount] = vDescriptorBuffer;

        VkWriteDescriptorSet vDesctiptorWrite = {};
        vDesctiptorWrite.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        vDesctiptorWrite.dstSet = vData.mDescriptorSet;
        vDesctiptorWrite.dstBinding = 0;
        vDesctiptorWrite.dstArrayElement = 0;
        vDesctiptorWrite.descriptorCount = 1;
        vDesctiptorWrite.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vDesctiptorWrite.pBufferInfo = &vDescriptorBufferInfo[vIndex*vBufferCount];


        VkDescriptorBufferInfo vDescriptorBuffer_InnerVolume = {};
        mRenderingPrimitive.GetInnerVolumeBuffer(vDescriptorBuffer_InnerVolume.buffer, vDescriptorBuffer_InnerVolume.offset, vDescriptorBuffer_InnerVolume.range);
        vDescriptorBufferInfo[vIndex*vBufferCount + 1] = vDescriptorBuffer_InnerVolume;

        VkWriteDescriptorSet vDesctiptorWrite_InnerVolume = {};
        vDesctiptorWrite_InnerVolume.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        vDesctiptorWrite_InnerVolume.dstSet = vData.mDescriptorSet;
        vDesctiptorWrite_InnerVolume.dstBinding = 1;
        vDesctiptorWrite_InnerVolume.dstArrayElement = 0;
        vDesctiptorWrite_InnerVolume.descriptorCount = 1;
        vDesctiptorWrite_InnerVolume.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vDesctiptorWrite_InnerVolume.pBufferInfo = &vDescriptorBufferInfo[vIndex*vBufferCount+1];



        VkDescriptorBufferInfo vDescriptorBuffer_LeafVolume = {};
        mRenderingPrimitive.GetLeafVolumeBuffer(vDescriptorBuffer_LeafVolume.buffer, vDescriptorBuffer_LeafVolume.offset, vDescriptorBuffer_LeafVolume.range);
        vDescriptorBufferInfo[vIndex*vBufferCount + 2] = vDescriptorBuffer_LeafVolume;

        VkWriteDescriptorSet vDesctiptorWrite_LeafVolume = {};
        vDesctiptorWrite_LeafVolume.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        vDesctiptorWrite_LeafVolume.dstSet = vData.mDescriptorSet;
        vDesctiptorWrite_LeafVolume.dstBinding = 2;
        vDesctiptorWrite_LeafVolume.dstArrayElement = 0;
        vDesctiptorWrite_LeafVolume.descriptorCount = 1;
        vDesctiptorWrite_LeafVolume.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vDesctiptorWrite_LeafVolume.pBufferInfo = &vDescriptorBufferInfo[vIndex*vBufferCount+2];


        VkDescriptorBufferInfo vDescriptorBuffer_Light = {};
        mRenderingPrimitive.GetLightBuffer(vDescriptorBuffer_Light.buffer, vDescriptorBuffer_Light.offset, vDescriptorBuffer_Light.range);
        vDescriptorBufferInfo[vIndex*vBufferCount + 3] = vDescriptorBuffer_Light;

        VkWriteDescriptorSet vDesctiptorWrite_Light = {};
        vDesctiptorWrite_Light.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        vDesctiptorWrite_Light.dstSet = vData.mDescriptorSet;
        vDesctiptorWrite_Light.dstBinding = 3;
        vDesctiptorWrite_Light.dstArrayElement = 0;
        vDesctiptorWrite_Light.descriptorCount = 1;
        vDesctiptorWrite_Light.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vDesctiptorWrite_Light.pBufferInfo = &vDescriptorBufferInfo[vIndex*vBufferCount+3];


        VkDescriptorBufferInfo vDescriptorBuffer_Photonmap = {};
        mRenderingPrimitive.GetPhotonmapBuffer(vDescriptorBuffer_Photonmap.buffer, vDescriptorBuffer_Photonmap.offset, vDescriptorBuffer_Photonmap.range);
        vDescriptorBufferInfo[vIndex*vBufferCount + 4] = vDescriptorBuffer_Photonmap;

        VkWriteDescriptorSet vDesctiptorWrite_Photonmap = {};
        vDesctiptorWrite_Photonmap.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        vDesctiptorWrite_Photonmap.dstSet = vData.mDescriptorSet;
        vDesctiptorWrite_Photonmap.dstBinding = 4;
        vDesctiptorWrite_Photonmap.dstArrayElement = 0;
        vDesctiptorWrite_Photonmap.descriptorCount = 1;
        vDesctiptorWrite_Photonmap.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vDesctiptorWrite_Photonmap.pBufferInfo = &vDescriptorBufferInfo[vIndex*vBufferCount+4];



        VkDescriptorBufferInfo vDescriptorBuffer_Materials = {};
        mRenderingPrimitive.GetMaterialBuffer(vDescriptorBuffer_Materials.buffer, vDescriptorBuffer_Materials.offset, vDescriptorBuffer_Materials.range);
        vDescriptorBufferInfo[vIndex*vBufferCount + 5] = vDescriptorBuffer_Materials;

        VkWriteDescriptorSet vDesctiptorWrite_Materials = {};
        vDesctiptorWrite_Materials.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        vDesctiptorWrite_Materials.dstSet = vData.mDescriptorSet;
        vDesctiptorWrite_Materials.dstBinding = 5;
        vDesctiptorWrite_Materials.dstArrayElement = 0;
        vDesctiptorWrite_Materials.descriptorCount = 1;
        vDesctiptorWrite_Materials.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vDesctiptorWrite_Materials.pBufferInfo = &vDescriptorBufferInfo[vIndex*vBufferCount+5];



        VkDescriptorBufferInfo vDescriptorBuffer_Cache = {};
        mRenderingPrimitive.GetCacheBuffer(vDescriptorBuffer_Cache.buffer, vDescriptorBuffer_Cache.offset, vDescriptorBuffer_Cache.range);
        vDescriptorBufferInfo[vIndex*vBufferCount + 6] = vDescriptorBuffer_Cache;

        VkWriteDescriptorSet vDesctiptorWrite_Cache = {};
        vDesctiptorWrite_Cache.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        vDesctiptorWrite_Cache.dstSet = vData.mDescriptorSet;
        vDesctiptorWrite_Cache.dstBinding = 6;
        vDesctiptorWrite_Cache.dstArrayElement = 0;
        vDesctiptorWrite_Cache.descriptorCount = 1;
        vDesctiptorWrite_Cache.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
        vDesctiptorWrite_Cache.pBufferInfo = &vDescriptorBufferInfo[vIndex*vBufferCount+6];

        vDesctiptorWrites[vIndex*vBufferCount] = vDesctiptorWrite;
        vDesctiptorWrites[vIndex*vBufferCount + 1] = vDesctiptorWrite_InnerVolume;
        vDesctiptorWrites[vIndex*vBufferCount + 2] = vDesctiptorWrite_LeafVolume;
        vDesctiptorWrites[vIndex*vBufferCount + 3] = vDesctiptorWrite_Light;
        vDesctiptorWrites[vIndex*vBufferCount + 4] = vDesctiptorWrite_Photonmap;
        vDesctiptorWrites[vIndex*vBufferCount + 5] = vDesctiptorWrite_Materials;
        vDesctiptorWrites[vIndex*vBufferCount + 6] = vDesctiptorWrite_Cache;
    }

    vkUpdateDescriptorSets(mRenderContext->mDevice, static_cast<uint32_t>(vDesctiptorWrites.size()), vDesctiptorWrites.data(), 0, nullptr);
    //omfg
}

void ArrakisRenderObjectVulkan::PrepareFrameBuffers()
{
    CreateDepthBuffer();
    VkResult U_ASSERT_ONLY vResult;
    
    mRenderInfo->GetSwapchainImages(mRenderImages);

	std::vector<VkFramebuffer>& vFramebuffers = mRenderContext->mFramebuffers;

    assert(vFramebuffers.empty());

    uint32_t vImagesSize = mRenderImages.mImages.size();
    mRenderImages.mImageViews.reserve(vImagesSize);
    vFramebuffers.reserve(vImagesSize);

    for (auto vImage : mRenderImages.mImages) {
        VkImageViewCreateInfo vViewInfo = {};
        vViewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        vViewInfo.image = vImage;
        vViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        vViewInfo.format = mRenderContext->mFormat;
        vViewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        vViewInfo.subresourceRange.levelCount = 1;
        vViewInfo.subresourceRange.layerCount = 1;

        VkImageView vView;
        vResult = vkCreateImageView(mRenderContext->mDevice, &vViewInfo, nullptr, &vView);
        assert(vResult == VK_SUCCESS);
        mRenderImages.mImageViews.push_back(vView);


        std::array<VkImageView, 2> vAttachments = {vView,mDepthImageView};

        VkFramebufferCreateInfo vFrameBufferInfo = {};
        vFrameBufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        vFrameBufferInfo.renderPass = mRenderContext->mRenderPass;
        vFrameBufferInfo.attachmentCount = vAttachments.size();
        vFrameBufferInfo.pAttachments = vAttachments.data();
        vFrameBufferInfo.width = mRenderContext->mExtent.width;
        vFrameBufferInfo.height = mRenderContext->mExtent.height;
        vFrameBufferInfo.layers = 1;

        VkFramebuffer vFrameBuffer;
        vResult = vkCreateFramebuffer(mRenderContext->mDevice, &vFrameBufferInfo, nullptr, &vFrameBuffer);
        assert(vResult == VK_SUCCESS);

        vFramebuffers.push_back(vFrameBuffer);             
    }
}

void ArrakisRenderObjectVulkan::CreateDepthBuffer()
{
    VkFormat vDepthFormat = mRenderContext->FindDepthFormat();

    mRenderContext->CreateImage(mRenderContext->mExtent.width, mRenderContext->mExtent.height, vDepthFormat, VK_IMAGE_TILING_OPTIMAL, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, mDepthImage, mDepthImageMemory);
    mRenderContext->CreateImageView(mDepthImage, vDepthFormat, VK_IMAGE_ASPECT_DEPTH_BIT, mDepthImageView);

    mRenderContext->TransitionImageLayout(mDepthImage, vDepthFormat, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
}

void ArrakisRenderObjectVulkan::FreeDepthBuffer()
{
    //TODO
    //vkDestroyImageView(device, mDepthImageView);
    //vkFreeMemory(device, mDepthImageMemory);
    //vkDestroyImage(device, mDepthImage);
}