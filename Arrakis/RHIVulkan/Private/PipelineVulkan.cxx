//this has to be included before header. TODO: can we fix it?
#include "Core/Public/Scene/Mesh.h"

#include "RHIVulkan/Public/PipelineVulkan.h"

#include <cassert>
#include <iterator>

#include "RHIVulkan/Public/PipelineLayoutVulkan.h"
#include "RHIVulkan/Public/RHIContextVulkan.h"
#include "RHIVulkan/Public/RenderContextVulkan.h"
#include "RHIVulkan/Public/ShaderStageInfoVulkan.h"

PipelineVulkan::PipelineVulkan(
  DeviceVulkan* aDevice, RHIContext* aContext, PipelineType aType,
  PipelineLayoutVulkan* aLayout,
  std::vector<UniquePtr<ShaderStageInfoVulkan>>&& aInfo)
  : Pipeline(aType) {
    if (aType == GRAPHICSPIPELINE) {
        CreateGraphicsPipeline(aDevice, aContext, aLayout, std::move(aInfo));
    }
    else {
        CreateComputePipeline(aDevice, aLayout, std::move(aInfo));
    }
}

PipelineVulkan::~PipelineVulkan() {
}

void PipelineVulkan::CreateGraphicsPipeline(
  DeviceVulkan* aDevice, RHIContext* aContext, PipelineLayoutVulkan* aLayout,
  std::vector<UniquePtr<ShaderStageInfoVulkan>>&& aInfo) {
    RHIContextVulkan* vContext = static_cast<RHIContextVulkan*>(aContext);
    auto vRenderContext = static_cast<RenderContextVulkan*>(vContext->getRendererContext());
    VkResult U_ASSERT_ONLY vResult;

    // Get Shader stages
    std::vector<VkPipelineShaderStageCreateInfo> vVertShaderStageInfos;
    std::transform(
      aInfo.cbegin(), aInfo.cend(),
      std::inserter(vVertShaderStageInfos, vVertShaderStageInfos.end()),
      [](const UniquePtr<ShaderStageInfoVulkan>& info) { return info->getStage(); });

    // Vertex input info

    VkVertexInputBindingDescription vBindingDescription = {};
    vBindingDescription.binding = 0;
    vBindingDescription.stride = sizeof(Vertex);
    vBindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;

    std::array<VkVertexInputAttributeDescription, 3> vAttributeDescriptions = {};
    vAttributeDescriptions[0].binding = 0;
    vAttributeDescriptions[0].location = 0;
    vAttributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
    vAttributeDescriptions[0].offset = offsetof(Vertex, pos);
    vAttributeDescriptions[1].binding = 0;
    vAttributeDescriptions[1].location = 1;
    vAttributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
    vAttributeDescriptions[1].offset = offsetof(Vertex, normal);
    vAttributeDescriptions[2].binding = 0;
    vAttributeDescriptions[2].location = 2;
    vAttributeDescriptions[2].format = VK_FORMAT_R32G32B32_SFLOAT;
    vAttributeDescriptions[2].offset = offsetof(Vertex, color);

    VkPipelineVertexInputStateCreateInfo vVertexInputInfo = {};
    vVertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vVertexInputInfo.vertexBindingDescriptionCount = 1;
    vVertexInputInfo.pVertexBindingDescriptions = &vBindingDescription;
    vVertexInputInfo.vertexAttributeDescriptionCount = vAttributeDescriptions.size();
    vVertexInputInfo.pVertexAttributeDescriptions = vAttributeDescriptions.data();

    //Inout assembly
    VkPipelineInputAssemblyStateCreateInfo vInputAssembly = {};
    vInputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    vInputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    vInputAssembly.primitiveRestartEnable = VK_FALSE;

    // TODO
    VkExtent2D vTODOExtent;
    vTODOExtent.width = 1920;
    vTODOExtent.height = 1080;

    //Viewport and scissor
    VkViewport vViewport = {};
    vViewport.x = 0.0f;
    vViewport.y = 0.0f;
    vViewport.width = vTODOExtent.width;
    vViewport.height = vTODOExtent.height;
    vViewport.minDepth = 0.0f;
    vViewport.maxDepth = 1.0f;
    VkRect2D vScissor = {};
    vScissor.offset = {0, 0};
    vScissor.extent = vTODOExtent;
    VkPipelineViewportStateCreateInfo vViewportState = {};
    vViewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    vViewportState.viewportCount = 1;
    vViewportState.pViewports = &vViewport;
    vViewportState.scissorCount = 1;
    vViewportState.pScissors = &vScissor;

    //Rasterizer
    VkPipelineRasterizationStateCreateInfo vRasterizer = {};
    vRasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    vRasterizer.depthClampEnable = VK_FALSE;
    vRasterizer.rasterizerDiscardEnable = VK_FALSE;
    vRasterizer.polygonMode = VK_POLYGON_MODE_FILL;
    vRasterizer.lineWidth = 1.0f;
    vRasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
    vRasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
    vRasterizer.depthBiasEnable = VK_FALSE;
    vRasterizer.depthBiasConstantFactor = 0.0f;  // Optional
    vRasterizer.depthBiasClamp = 0.0f;           // Optional
    vRasterizer.depthBiasSlopeFactor = 0.0f;     // Optional

    //Multisampling
    VkPipelineMultisampleStateCreateInfo vMultisampling = {};
    vMultisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    vMultisampling.sampleShadingEnable = VK_FALSE;
    vMultisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    vMultisampling.minSampleShading = 1.0f;           // Optional
    vMultisampling.pSampleMask = nullptr;             // Optional
    vMultisampling.alphaToCoverageEnable = VK_FALSE;  // Optional
    vMultisampling.alphaToOneEnable = VK_FALSE;       // Optional

    //Colour blending
    VkPipelineColorBlendAttachmentState vColorBlendAttachment = {};
    vColorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT
                                           | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    vColorBlendAttachment.blendEnable = VK_FALSE;
    vColorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;   // Optional
    vColorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO;  // Optional
    vColorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;              // Optional
    vColorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;   // Optional
    vColorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;  // Optional
    vColorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;              // Optional

    VkPipelineColorBlendStateCreateInfo vColorBlending = {};
    vColorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    vColorBlending.logicOpEnable = VK_FALSE;
    vColorBlending.logicOp = VK_LOGIC_OP_COPY;  // Optional
    vColorBlending.attachmentCount = 1;
    vColorBlending.pAttachments = &vColorBlendAttachment;
    vColorBlending.blendConstants[0] = 0.0f;  // Optional
    vColorBlending.blendConstants[1] = 0.0f;  // Optional
    vColorBlending.blendConstants[2] = 0.0f;  // Optional
    vColorBlending.blendConstants[3] = 0.0f;  // Optional

    //Depth stencil
    VkPipelineDepthStencilStateCreateInfo vDepthStencil = {};
    vDepthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    vDepthStencil.depthTestEnable = VK_TRUE;
    vDepthStencil.depthWriteEnable = VK_TRUE;
    vDepthStencil.depthCompareOp = VK_COMPARE_OP_LESS;
    vDepthStencil.depthBoundsTestEnable = VK_FALSE;
    vDepthStencil.minDepthBounds = 0.0f;  // Optional
    vDepthStencil.maxDepthBounds = 1.0f;  // Optional
    vDepthStencil.stencilTestEnable = VK_FALSE;
    vDepthStencil.front = {};  // Optional
    vDepthStencil.back = {};   // Optional

    //Dynamic state
    VkDynamicState vDynamicStates[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_LINE_WIDTH};

    VkPipelineDynamicStateCreateInfo vDynamicState = {};
    vDynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    vDynamicState.dynamicStateCount = 2;
    vDynamicState.pDynamicStates = vDynamicStates;

    VkGraphicsPipelineCreateInfo vPipelineCreateInfo = {};
    vPipelineCreateInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    vPipelineCreateInfo.stageCount = vVertShaderStageInfos.size();
    vPipelineCreateInfo.pStages = vVertShaderStageInfos.data();
    vPipelineCreateInfo.pVertexInputState = &vVertexInputInfo;
    vPipelineCreateInfo.pInputAssemblyState = &vInputAssembly;
    vPipelineCreateInfo.pViewportState = &vViewportState;
    vPipelineCreateInfo.pRasterizationState = &vRasterizer;
    vPipelineCreateInfo.pMultisampleState = &vMultisampling;
    vPipelineCreateInfo.pDepthStencilState = &vDepthStencil;
    vPipelineCreateInfo.pColorBlendState = &vColorBlending;
    vPipelineCreateInfo.pDynamicState = nullptr;  // Optional
    vPipelineCreateInfo.layout = aLayout->getLayout();
    vPipelineCreateInfo.renderPass = vRenderContext->GetRenderPass();
    vPipelineCreateInfo.subpass = 0;
    vResult = vkCreateGraphicsPipelines(aDevice->GetDevice(), VK_NULL_HANDLE, 1,
                                        &vPipelineCreateInfo, nullptr, &mPipeline);
    assert(vResult == VK_SUCCESS);
}

void PipelineVulkan::CreateComputePipeline(
  DeviceVulkan* aDevice, PipelineLayoutVulkan* aLayout,
  std::vector<UniquePtr<ShaderStageInfoVulkan>>&& aInfo) {
    VkResult U_ASSERT_ONLY vResult;

    assert(aInfo.size() == 1);
    VkComputePipelineCreateInfo vPipelineCreateInfo = {};
    vPipelineCreateInfo.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    vPipelineCreateInfo.pNext = nullptr;
    vPipelineCreateInfo.flags = 0;
    vPipelineCreateInfo.stage = aInfo[0]->getStage();
    vPipelineCreateInfo.layout = aLayout->getLayout();

    vResult = vkCreateComputePipelines(aDevice->GetDevice(), VK_NULL_HANDLE, 1,
                                       &vPipelineCreateInfo, nullptr, &mPipeline);
    assert(vResult == VK_SUCCESS);
}
