#pragma once

#include "ArrakisTools.h"
#include <string>
#include <unordered_map>
#include <memory>


#include <vulkan/vulkan.h>
#include <glslang/Include/ResourceLimits.h>
#include <glslang/Public/ShaderLang.h>

namespace pipelinestage{
    enum SHADER
    {
        VERTEX, 
        TESS_CONTROL,
        TESS_EVAL,
        GEOM,
        FRAGMENT,
        COMPUTE//not sure if we need it
    };
};

class ArrakisShaderSourceVulkan; //shall do the bitplane way
class ArrakisShaderManagerVulkan{
public:
    typedef std::shared_ptr<ArrakisShaderManagerVulkan> tPtr;
    typedef std::shared_ptr<const ArrakisShaderManagerVulkan> tConstPtr;

    ArrakisShaderManagerVulkan();
    void Compile(const std::string& aShaderSourceDst, VkPipelineShaderStageCreateInfo& aShaderStage, const VkDevice& aDevice) const; 

private:
    void InitResources(TBuiltInResource& aResources) const;
    EShLanguage FindLanguage(VkShaderStageFlagBits aShaderType) const;
    bool GLSLtoSPV(const VkShaderStageFlagBits aShaderType, const char* aShaderSrc, std::vector<unsigned int>& aSPIRV) const;

    std::unordered_map<uint32_t, unsigned int> mShadersSPIRV;//later assetmanager
};