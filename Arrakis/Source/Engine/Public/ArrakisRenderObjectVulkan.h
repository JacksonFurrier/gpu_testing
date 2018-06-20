#pragma once

#include <memory>
#include <vulkan/vulkan.h>

#include "ArrakisRenderThread.h"
#include "ArrakisFramebuffer.h"
#include "ArrakisBackbuffer.h"
#include "ArrakisRenderImagesVulkan.h"

//for testing purposes
#include "ArrakisRenderContextVulkan.h"
#include "ArrakisRenderingPrimitiveVulkan.h"
#include "ArrakisRenderingSimulation.h"
#include "ArrakisRenderInfo.h"

//for testing purposes
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>

class ArrakisRenderObjectVulkan{ //what the fuck is this
public:    

    struct FrameData {        
        FrameData()
          : mFence(), mPrimaryCmd(), mWorkerCmds(), mBuffer(), mBase(), mDescriptorSet()
        {            
        }

        VkFence mFence;

        VkCommandBuffer mPrimaryCmd;
        std::vector<VkCommandBuffer> mWorkerCmds;

        VkBuffer mBuffer;
        VkBuffer mTransferBuffer;
        uint8_t* mBase;
        VkDescriptorSet mDescriptorSet;
    };

    typedef std::shared_ptr<ArrakisRenderObjectVulkan> tPtr;
    typedef std::shared_ptr<const ArrakisRenderObjectVulkan> tConstPtr;

    explicit ArrakisRenderObjectVulkan(const uint32_t aThreadCount, ArrakisRenderInfo::tPtr& aInfoPtr,
                                       const uint32_t aFramebufferCount, ArrakisRenderContextVulkan::tPtr aRenderContext);
    

    void AcquireBackBuffer();    
    void CreateFrameData(); //soon to be asset manager mix-in
    void AllocateMemory();

    void Render();
    void Present();

    void Draw(const uint32_t aThreadIndex, VkFramebuffer aFramebuffer);
    void DrawObject(const ArrakisRenderingSimulation::Object& aObject, FrameData& aFrameData, VkCommandBuffer aCommandBuffer);
    void UpdateSimulation(const uint32_t aThreadIndex);

    void StartThreads() const;
    void InitPipeline();
    void Simulate();
private:
    ArrakisRenderObjectVulkan();

    void CreateFences();
    void CreateCommandBuffers();

    //for using push constants
    void CreateBuffers();
    void CreateBufferMemory();
    //void CreateDescriptorSetLayout();
    void CreateDescriptorSets();
    void PrepareFrameBuffers();

    void AttachRenderPass();

    void CreateDepthBuffer();
    void FreeDepthBuffer();

    std::vector<FrameData> mFrameData;
    uint32_t mFrameIndex;
    VkDevice mDevice;
    VkQueue mQueue;

    VkRenderPassBeginInfo mRenderPassBeginInfo;

    VkCommandBufferBeginInfo mPrimaryCmdBeginInfo;
    VkPipelineStageFlags mPrimaryCmdSubmitWaitStages;
    VkSubmitInfo mPrimaryCmdSubmitInfo;

    ArrakisBackbuffer mAcquiredBackbuffer;
    ArrakisFramebuffer mFramebuffers;//fix me

    ArrakisRenderInfo::tPtr mRenderInfo;
    ArrakisRenderContextVulkan::tPtr mRenderContext;

    //new stuff shall be in Info
    int mFrameDataIndex;
    bool mUsePushConstants;
    uint32_t mQueueFamily;

    VkCommandPool mPrimaryCommandPool;
    std::vector<VkCommandPool> mWorkerCommandPools;
    VkPhysicalDeviceProperties mGPUProperties;
    std::vector<VkMemoryPropertyFlags> mMemoryFlags;
    VkDeviceMemory mFrameDataMemory;
    VkDescriptorPool mDescriptorPool;
    VkDescriptorSetLayout mDescriptorSetLayout;
    VkExtent2D mExtent;
    //new stuff

    VkRenderPass mRenderPass;    
    ArrakisRenderImagesVulkan mRenderImages;
    VkFormat mFormat; //handle me

    //way more new stuff
    VkViewport mViewPort;
    VkRect2D mScissor;
    VkPipeline mPipeline;
    //way more new stuff    

    ArrakisRenderingPrimitiveVulkan mRenderingPrimitive;
    ArrakisRenderingSimulation mRenderingSimulation; 


    /*3rd redesign -> might add development story */
    class ArrakisRenderThreadPoolVulkan* mRenderingEntity;//here comes the trick
    const uint32_t mThreadCount;


    VkImage mDepthImage;
    VkDeviceMemory mDepthImageMemory;
    VkImageView mDepthImageView;
};