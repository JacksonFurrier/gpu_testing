#include "ArrakisDynamicRHIVulkan.h"
#include "ArrakisBufferVulkan.h"
#include "ArrakisDescriptorSetVulkan.h"
#include "ArrakisDescriptorSetLayoutVulkan.h"
#include "ArrakisDescriptorPoolVulkan.h"
#include "ArrakisWindowVulkan.h"
#include "ArrakisPipelineLayoutVulkan.h"
#include "ArrakisShaderStageInfoVulkan.h"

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

ArrakisWindow* RHICreateWindow(uint32_t aWidth, uint32_t aHeight, const char* aTitle, void* aWindow)
{
    return new ArrakisWindowVulkan();
}

void RHIResizeViewport()
{

}

void RHISetContext(ArrakisWindow* aWindow)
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
ArrakisDescriptorSet* ArrakisDynamicRHIVulkan::RHICreateDescriptorSet(const ArrakisDescriptorPool* aPool, const ArrakisDescriptorSetLayout* aLayout,
                                                                     const uint32_t aCount)
{
    return new ArrakisDescriptorSetVulkan(mDevice, dynamic_cast<const ArrakisDescriptorPoolVulkan*>(aPool),
                                          dynamic_cast<const ArrakisDescriptorSetLayoutVulkan*>(aLayout), aCount);
}


ArrakisDescriptorSetLayout* ArrakisDynamicRHIVulkan::RHICreateDescriptorSetLayout(const uint32_t aDescriptorCount, const std::vector<ArrakisBufferType> aTypes,
                                                                                  const ArrakisShaderStage aStage)
{
    return new ArrakisDescriptorSetLayoutVulkan(mDevice, aTypes, aDescriptorCount, aStage);
}

ArrakisDescriptorPool* ArrakisDynamicRHIVulkan::RHICreateDescriptorPool(const uint32_t aSize)
{
    return new ArrakisDescriptorPoolVulkan(mDevice, aSize);
}

void ArrakisDynamicRHIVulkan::RHICreateBuffer(const ArrakisBuffer& aBuffer, uint64_t aSize)
{
    //do nothing;
}

ArrakisBuffer* ArrakisDynamicRHIVulkan::RHICreateBuffer(const ArrakisBufferType& aType, const uint32_t& aDescriptorIndex,
                                                        const uint32_t& aBindingIndex, uint64_t aSize)
{
    return new ArrakisBufferVulkan(mDevice, aType, aDescriptorIndex, aBindingIndex, aSize);
}

ArrakisPipelineLayout* ArrakisDynamicRHIVulkan::RHICreatePipelineLayout(ArrakisDescriptorSetLayout* aLayout)
{
    return new ArrakisPipelineLayoutVulkan(mDevice, aLayout);
}

ArrakisPipelineLayout* ArrakisDynamicRHIVulkan::RHICreatePipelineLayout(std::vector<ArrakisDescriptorSetLayout*>& aLayouts)
{
    return new ArrakisPipelineLayoutVulkan(mDevice, aLayouts);
}

ArrakisPipelineLayout* ArrakisDynamicRHIVulkan::RHICreatePipelineLayout(std::vector<ArrakisDescriptorSetLayout>& aLayouts)
{
    return new ArrakisPipelineLayoutVulkan(mDevice, aLayouts);
}

ArrakisShaderStageInfo* ArrakisDynamicRHIVulkan::RHICreateShaderStage(const ArrakisShaderTransformed* aShader)
{
   return new ArrakisShaderStageInfoVulkan(mDevice, aShader);
}

ArrakisShaderStageInfo* ArrakisDynamicRHIVulkan::RHICreateShaderStage(const char* aSrcPath)
{
    return new ArrakisShaderStageInfoVulkan(mDevice, aSrcPath);
}

ArrakisShaderStageInfo* ArrakisDynamicRHIVulkan::RHICreateShaderStage(std::vector<uint32_t>& aSPIRSource)
{
    return new ArrakisShaderStageInfoVulkan(mDevice, aSPIRSource);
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
