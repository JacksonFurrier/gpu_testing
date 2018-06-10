#include "ArrakisDynamicRHIVulkan.h"
#include "ArrakisBufferVulkan.h"

ArrakisDynamicRHIVulkan::ArrakisDynamicRHIVulkan() :
 mInstance(), 
 mInstanceExtensions(),
 mInstanceLayers(),
 mViewports(),
 mDevices(),
 mDevice(nullptr),
 mApplicationName(),
 mPresentCount(0)
{
}

void ArrakisDynamicRHIVulkan::RHICreateSmaplerState()
{
}

void ArrakisDynamicRHIVulkan::RHICreateRasterizerState()
{
}

void ArrakisDynamicRHIVulkan::RHICreateBlendState()
{
}

void ArrakisDynamicRHIVulkan::RHIDepthStencilState()
{
}

void ArrakisDynamicRHIVulkan::RHICreateVertexShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTessControlShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTessEvalShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateGeometryShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreatePixelShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateFragmentShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateComputeShader()
{
}

void ArrakisDynamicRHIVulkan::RHICreateComputeFence()
{
}

void ArrakisDynamicRHIVulkan::RHICreateGraphicsPipelineState()
{
}

void ArrakisDynamicRHIVulkan::RHICreateIndexBuffer()
{
}

void ArrakisDynamicRHIVulkan::RHICreateVertexBuffer()
{
}

void ArrakisDynamicRHIVulkan::RHICreateSampler()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTexture()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTexture3D()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTexture2D()
{
}

void ArrakisDynamicRHIVulkan::RHICreateTexture2DArray()
{
}

void ArrakisDynamicRHIVulkan::RHICreateShaderResourceView()
{
}

void ArrakisDynamicRHIVulkan::RHIUpdateTexture2D()
{
}

void ArrakisDynamicRHIVulkan::RHIUpdateTexture3D()
{
}

void ArrakisDynamicRHIVulkan::RHICreateViewport()
{
}

void ArrakisDynamicRHIVulkan::RHIResizeViewport()
{
}

void ArrakisDynamicRHIVulkan::RHISuspendRendering()
{
}

void ArrakisDynamicRHIVulkan::RHIResumeRendering()
{
}

bool ArrakisDynamicRHIVulkan::RHIIsRenderingSuspended()
{
    return false;
}

void ArrakisDynamicRHIVulkan::RHICreateBuffer(const ArrakisFrameGraphResource&& aBuffer, uint64_t aSize)
{

}

ArrakisFrameGraphResource* ArrakisDynamicRHIVulkan::RHICreateBuffer(ArrakisBufferType& aType, const uint32_t& aDescriptorIndex,
                                                                    const uint32_t& aBindingIndex, uint64_t aSize)
{
    return new ArrakisBufferVulkan(mDevice, aType, aDescriptorIndex, aBindingIndex, aSize);
}
    
void ArrakisDynamicRHIVulkan::RHIGetSupportResolution()
{
}

void ArrakisDynamicRHIVulkan::RHIExecuteCommandList()
{
}

ArrakisComputeContext* ArrakisDynamicRHIVulkan::RHIGetDefaultComputeContext()
{
    return nullptr;
}

ArrakisRenderContext* ArrakisDynamicRHIVulkan::RHIGetDefaultContext()
{
    return nullptr;
}
