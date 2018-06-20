#pragma once
#include <vector>
#include <memory>


#include "ArrakisInputHandler.h"

class ArrakisRenderInfoImpl;
struct ArrakisRenderConnection;
class ArrakisRenderAssets;
struct ArrakisBackbuffer;
class ArrakisFramebuffer;

class ArrakisRenderContextVulkan; //trouble
class ArrakisRenderImagesVulkan;
class ArrakisRenderingPrimitiveVulkan;

class ArrakisRenderInfo
{
public:
    typedef std::shared_ptr<ArrakisRenderInfo> tPtr;
    typedef std::shared_ptr<const ArrakisRenderInfo> tConstPtr;

    typedef std::shared_ptr<ArrakisRenderInfoImpl> tImplPtr;
    typedef std::shared_ptr<const ArrakisRenderInfoImpl> tConstImplPtr;

    typedef std::shared_ptr<ArrakisRenderConnection> tConnectionPtr;
    typedef std::shared_ptr<const ArrakisRenderConnection> tConstConnectionPtr;

    typedef std::shared_ptr<ArrakisFramebuffer> tFramePtr;
    typedef std::shared_ptr<const ArrakisFramebuffer> tConstFramePtr;

    typedef std::shared_ptr<ArrakisRenderContextVulkan> tRenderContextPtr;
    typedef std::shared_ptr<const ArrakisRenderContextVulkan> tConstRenderContextVulkanPtr;

    explicit ArrakisRenderInfo(const std::string& aApplicationName);
    explicit ArrakisRenderInfo(const std::string& aApplicationName, tRenderContextPtr aRenderContext);
    
    void InitSwapchainExtension(const ArrakisRenderConnection& aConnection) const;
    void InitDevice() const;
    void InitCommandPool() const;
    void InitBackBuffer() const;
    void InitSwapchain() const;

    void InitRenderPass() const;
    void InitShaders() const;
    void InitDescriptorSetLayout() const;
    void InitPipelineLayout() const;
    void InitPipeline(ArrakisRenderingPrimitiveVulkan& aRenderingPrimitive) const; //will be really complicated in the end

    void ResizeSwapchain(const uint32_t aWidth = 512, const uint32_t aHeight = 512) const;
    void AcquireBackBuffer() const;
    void Present() const;

    void HandleKey(ArrakisInput::Key aKey) const;
    void HandleMouse(ArrakisInput::Mouse aMouse, int32_t aPosX, int32_t aPosY);
    void HandleMouse(ArrakisInput::Mouse aMouse, const short aWheelDelta);
    void SetMousePos(float aMousePosX, float aMousePosY);
  
    void GetSwapchainImages(ArrakisRenderImagesVulkan& aRenderImages);
    std::string GetName() const;

    tImplPtr GetImpl() const;
    
	
    ~ArrakisRenderInfo();
    
private:

    void InitEnvironment() const;

    tImplPtr mImplPtr;
};
