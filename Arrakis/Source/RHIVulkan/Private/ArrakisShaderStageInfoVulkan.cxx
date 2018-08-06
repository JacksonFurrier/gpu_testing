#include "ArrakisShaderStageInfoVulkan.h"
#include <fstream> //use self developed later
#include <cassert>

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
	#define U_ASSERT_ONLY	
#endif

VkShaderStageFlagBits MapToVulkanShaderStageFlags(const ArrakisShaderStage aStage) //create utility namespace
{
    if(aStage == ArrakisShaderStage::COMPUTE)
    {
        return VK_SHADER_STAGE_COMPUTE_BIT;
    }
    if(aStage == ArrakisShaderStage::VERTEX)
    {
        return VK_SHADER_STAGE_VERTEX_BIT;
    }
    if(aStage == ArrakisShaderStage::TESSELATION_CONTROL)
    {
        return VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
    }
    if(aStage == ArrakisShaderStage::TESSELATION_EVALUATION)
    {
        return VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
    }
    if(aStage == ArrakisShaderStage::GEOMETRY)
    {
        return VK_SHADER_STAGE_GEOMETRY_BIT;
    }
    if(aStage == ArrakisShaderStage::FRAGMENT)
    {
        return VK_SHADER_STAGE_FRAGMENT_BIT;
    }
}

void ReadSPIRVFile(const char *path, std::vector<uint32_t>& aSPIRVSrc)
{
	FILE *vFile = fopen(path, "rb");
	if (!vFile)
	{
		fprintf(stderr, "Failed to read SPIRV File: %s\n", path);
		return; //error here
	}

	fseek(vFile, 0, SEEK_END);
	long vLength = ftell(vFile) / sizeof(uint32_t);
	rewind(vFile);

	aSPIRVSrc.resize(vLength);
	if (fread(aSPIRVSrc.data(), sizeof(uint32_t), vLength, vFile) != size_t(vLength))
		aSPIRVSrc.clear();

	fclose(vFile);
}

ArrakisShaderStageInfoVulkan::ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice)
{

}

ArrakisShaderStageInfoVulkan::ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice, const ArrakisShaderTransformed* aShader)
{
    VkResult U_ASSERT_ONLY vResult;

    std::vector<uint32_t> vSPIRVSrc;

    mStage.sType =
        VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    mStage.pNext = nullptr;
    mStage.pSpecializationInfo = nullptr;
    mStage.flags = 0;
    mStage.stage = MapToVulkanShaderStageFlags(aShader->GetStage());
    mStage.pName = "main"; //get from reflected shader later!

    //caching shall call this function!

    ReadSPIRVFile(aShader->GetPath(), vSPIRVSrc); //assumes that default we just use SPIRV shaders!

    VkShaderModuleCreateInfo vModuleCreateInfo;    
    vModuleCreateInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    vModuleCreateInfo.pNext = nullptr;
    vModuleCreateInfo.flags = 0;
    vModuleCreateInfo.codeSize = vSPIRVSrc.size() * sizeof(uint32_t);
    vModuleCreateInfo.pCode = vSPIRVSrc.data();

    vResult = vkCreateShaderModule(aDevice->GetDevice(), &vModuleCreateInfo, nullptr, &mStage.module);
    /*assert: was used here, but it turned out to be just a label, not an actual assert*/ assert(vResult == VK_SUCCESS);
}

ArrakisShaderStageInfoVulkan::ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice, const char* aSrcPath)
{
    //TODO
}

ArrakisShaderStageInfoVulkan::ArrakisShaderStageInfoVulkan(ArrakisDeviceVulkan* aDevice, std::vector<uint32_t>& aSPIRSource)
{
    //TODO
}

