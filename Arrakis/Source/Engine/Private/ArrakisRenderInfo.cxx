#include "ArrakisRenderInfo.h"
#include "ArrakisRenderInfoImpl.h"
#include "ArrakisBackbuffer.h"

ArrakisRenderInfo::ArrakisRenderInfo(const std::string& aApplicationName)
    : mImplPtr(std::make_shared<ArrakisRenderInfoImpl>(aApplicationName))
{
    InitEnvironment();
}

ArrakisRenderInfo::ArrakisRenderInfo(const std::string& aApplicationName, tRenderContextPtr aRenderContext) 
    : mImplPtr(std::make_shared<ArrakisRenderInfoImpl>(aApplicationName, aRenderContext))
{
    InitEnvironment();
}

void ArrakisRenderInfo::InitSwapchainExtension(const ArrakisRenderConnection& aConnection) const
{
    mImplPtr->InitSwapchainExtension(aConnection);
}

void ArrakisRenderInfo::InitDevice() const
{
    mImplPtr->InitDevice();
}

void ArrakisRenderInfo::InitCommandPool() const
{
    mImplPtr->InitCommandPool();
}

void ArrakisRenderInfo::InitBackBuffer() const
{
    mImplPtr->InitBackBuffer();
}

void ArrakisRenderInfo::InitSwapchain() const
{
    mImplPtr->InitSwapchain();
}

void ArrakisRenderInfo::InitRenderPass() const
{
    mImplPtr->InitRenderPass();
}

void ArrakisRenderInfo::InitShaders() const
{
    mImplPtr->InitShaders();
}

void ArrakisRenderInfo::InitDescriptorSetLayout() const
{
    mImplPtr->InitDescriptorSetLayout();
}

void ArrakisRenderInfo::InitPipelineLayout() const
{
    mImplPtr->InitPipelineLayout();
}

void ArrakisRenderInfo::InitPipeline(ArrakisRenderingPrimitiveVulkan& aRenderingPrimitive) const
{
    mImplPtr->InitPipeline(aRenderingPrimitive);
}

void ArrakisRenderInfo::ResizeSwapchain(const uint32_t aWidth, const uint32_t aHeight) const
{
    mImplPtr->ResizeSwapchain(aWidth, aHeight);
}

void ArrakisRenderInfo::AcquireBackBuffer() const
{
    mImplPtr->AcquireBackBuffer();
}

void ArrakisRenderInfo::Present() const
{
    mImplPtr->Present();
}

void ArrakisRenderInfo::HandleKey(ArrakisInput::Key aKey) const
{
    mImplPtr->HandleKey(aKey);
}

void ArrakisRenderInfo::HandleMouse(ArrakisInput::Mouse aMouse, int32_t aPosX, int32_t aPosY)
{
    mImplPtr->HandleMouse(aMouse, aPosX, aPosY);
}

void ArrakisRenderInfo::HandleMouse(ArrakisInput::Mouse aMouse, const short aWheelDelta)
{
    mImplPtr->HandleMouse(aMouse, aWheelDelta);
}

void ArrakisRenderInfo::SetMousePos(float aMousePosX, float aMousePosY)
{
    mImplPtr->SetMousePos(aMousePosX, aMousePosY);
}

void ArrakisRenderInfo::InitEnvironment() const
{
    mImplPtr->InitGlobalLayerProperties();
    mImplPtr->InitInstance();
    mImplPtr->InitEnumerateDevices();
}

ArrakisRenderInfo::tImplPtr ArrakisRenderInfo::GetImpl() const
{
	return mImplPtr;    
}

std::string ArrakisRenderInfo::GetName() const
{
	return mImplPtr->GetApplicationName();
}

ArrakisRenderInfo::~ArrakisRenderInfo()
{	
}

void ArrakisRenderInfo::GetSwapchainImages(ArrakisRenderImagesVulkan& aRenderImages)
{
    mImplPtr->GetSwapChainImages(aRenderImages);
}