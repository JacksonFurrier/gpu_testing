#include "RHIVulkan/Public/ArrakisShaderStageInfoVulkan.h"
#include <cassert>
#include <fstream>  //use self developed later
#include <iostream>
#include <string>

#if defined(NDEBUG) && defined(__GNUC__)
#    define U_ASSERT_ONLY __attribute__((unused))
#else
#    define U_ASSERT_ONLY
#endif

VkShaderStageFlagBits MapToVulkanShaderStageFlags(
  const ArrakisShaderStage aStage)  //create utility namespace
{
    if (aStage == ArrakisShaderStage::COMPUTE) {
        return VK_SHADER_STAGE_COMPUTE_BIT;
    }
    if (aStage == ArrakisShaderStage::VERTEX) {
        return VK_SHADER_STAGE_VERTEX_BIT;
    }
    if (aStage == ArrakisShaderStage::TESSELATION_CONTROL) {
        return VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
    }
    if (aStage == ArrakisShaderStage::TESSELATION_EVALUATION) {
        return VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
    }
    if (aStage == ArrakisShaderStage::GEOMETRY) {
        return VK_SHADER_STAGE_GEOMETRY_BIT;
    }
    if (aStage == ArrakisShaderStage::FRAGMENT) {
        return VK_SHADER_STAGE_FRAGMENT_BIT;
    }
}

void ReadSPIRVFile(const char* path, std::vector<uint32_t>& aSPIRVSrc) {
    FILE* vFile = fopen(path, "rb");
    if (!vFile) {
        fprintf(stderr, "Failed to read SPIRV File: %s\n", path);
        return;  //error here
    }

    fseek(vFile, 0, SEEK_END);
    long vLength = ftell(vFile) / sizeof(uint32_t);
    rewind(vFile);

    aSPIRVSrc.resize(vLength);
    if (fread(aSPIRVSrc.data(), sizeof(uint32_t), vLength, vFile) != size_t(vLength))
        aSPIRVSrc.clear();

    fclose(vFile);
}

void ReadGLSLFile(const char* path, std::string& aGLSL) {
    FILE* vFile = fopen(path, "rb");
    if (!vFile) {
        fprintf(stderr, "Failed to read GLSL File: %s\n", path);
        return;  //error here
    }

    fseek(vFile, 0, SEEK_END);
    long vLength = ftell(vFile);
    rewind(vFile);

    aGLSL.resize(vLength);
    if (fread(aGLSL.data(), sizeof(char), vLength, vFile) != size_t(vLength))
        aGLSL.clear();

    fclose(vFile);
}

ArrakisShaderStageInfoVulkan::ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice) {
}

ArrakisShaderStageInfoVulkan::ArrakisShaderStageInfoVulkan(
  ArrakisDeviceVulkan* aDevice, const ArrakisShaderTransformed* aShader) {
    VkResult U_ASSERT_ONLY vResult;

    mStage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    mStage.pNext = nullptr;
    mStage.pSpecializationInfo = nullptr;
    mStage.flags = 0;
    mStage.stage = MapToVulkanShaderStageFlags(aShader->GetStage());
    mStage.pName = "main";  //get from reflected shader later!

    std::vector<uint32_t> vSPIRVSrc;
    if (std::string(aShader->GetPath()).find(".spv") != std::string::npos) {
        ReadSPIRVFile(aShader->GetPath(), vSPIRVSrc);
        if (vSPIRVSrc.size() == 0) {
            std::cerr << "Could not find shader: " << aShader->GetPath() << std::endl;
        }
    }
    else {
        std::string vGLSL;
        ReadGLSLFile(aShader->GetPath(), vGLSL);

        std::cerr << "Cannot compile glsl to spirv currently" << std::endl;  // TODO
    }

    VkShaderModuleCreateInfo vCreateInfo = {};
    vCreateInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    vCreateInfo.codeSize = vSPIRVSrc.size() * 4;
    vCreateInfo.pCode = reinterpret_cast<const uint32_t*>(vSPIRVSrc.data());
    vResult = vkCreateShaderModule(aDevice->GetDevice(), &vCreateInfo, nullptr, &mStage.module);
    assert(vResult == VK_SUCCESS);
}

ArrakisShaderStageInfoVulkan::ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice,
                                                           const char* aSrcPath) {
}

ArrakisShaderStageInfoVulkan::ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice,
                                                           std::vector<uint32_t>& aSPIRSource) {
    VkResult U_ASSERT_ONLY vResult;

    //caching shall call this function!

    VkShaderModuleCreateInfo vModuleCreateInfo;
    vModuleCreateInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    vModuleCreateInfo.pNext = nullptr;
    vModuleCreateInfo.flags = 0;
    vModuleCreateInfo.codeSize = aSPIRSource.size() * sizeof(uint32_t);
    vModuleCreateInfo.pCode = aSPIRSource.data();

    vResult =
      vkCreateShaderModule(aDevice->GetDevice(), &vModuleCreateInfo, nullptr, &mStage.module);
    assert(vResult == VK_SUCCESS);
}
