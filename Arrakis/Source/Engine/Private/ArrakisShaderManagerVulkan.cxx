#include "ArrakisShaderManagerVulkan.h"
#include <SPIRV/GlslangToSpv.h> //magic magic magic -> this bunny has no fkin clue
                                //- (\(\
                                //(= ':')
                                //(..(")(")
#include <fstream>

#if defined(NDEBUG) && defined(__GNUC__)
#define U_ASSERT_ONLY __attribute__((unused))
#else
	#define U_ASSERT_ONLY
	#include <cassert>
#endif


ArrakisShaderManagerVulkan::ArrakisShaderManagerVulkan()
{
    
}

void ArrakisShaderManagerVulkan::Compile(const std::string& aShaderSourceDst, VkPipelineShaderStageCreateInfo& aShaderStage, const VkDevice& aDevice) const
{    
    if (aShaderSourceDst.empty()) {
        return;
    }

    glslang::InitializeProcess();

    VkShaderModuleCreateInfo vModuleCreateInfo;

    VkResult U_ASSERT_ONLY vResult;
    bool U_ASSERT_ONLY vReturnValue;

    const std::string vShaderType = aShaderSourceDst.substr(aShaderSourceDst.size() - 4, aShaderSourceDst.size() - 1);

    std::string vLine, vText; //ugly but its good for now
    std::ifstream vInFile(aShaderSourceDst);

    while (std::getline(vInFile, vLine))
    {
        vText += vLine + "\n";
    }

    //std::cout<<md5(vText)<<std::endl;

    const char* vShaderSrc = vText.c_str();

    VkShaderStageFlagBits vStageFlags;
    if ( !vShaderType.compare("vert") ) {
        vStageFlags = VK_SHADER_STAGE_VERTEX_BIT;
    }

    if (!vShaderType.compare("frag")) {
        vStageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
    }

	if(!vShaderType.compare("comp"))
	{
		vStageFlags = VK_SHADER_STAGE_COMPUTE_BIT;
	}

    std::vector<unsigned int> vShaderSPIRVSrc;
    aShaderStage.sType =
        VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    aShaderStage.pNext = NULL;
    aShaderStage.pSpecializationInfo = NULL;
    aShaderStage.flags = 0;
    aShaderStage.stage = vStageFlags;
    aShaderStage.pName = "main";


    bool vNeedToCompile = true;
    std::string vHash = md5(vText);

    std::ifstream vInFileSpirV(aShaderSourceDst + ".cache", std::ios::binary);
    if (vInFileSpirV.is_open()) {
        uint32_t vSLen;
        vInFileSpirV.read(reinterpret_cast<char*>(&vSLen), sizeof(vSLen));
        if (vSLen < 1024) { //for security
            char *vBuffer = new char[vSLen];
            vInFileSpirV.read(vBuffer, vSLen);
            std::string vOld(vBuffer, vSLen);
            delete [] vBuffer;
            if (vOld == vHash) {
                std::cout<<"Loading shader from cache: "<<(aShaderSourceDst + ".cache")<<std::endl;
                vNeedToCompile = false;
                uint32_t vLen;
                vInFileSpirV.read(reinterpret_cast<char *>(&vLen), sizeof(vLen));
                vShaderSPIRVSrc.resize(vLen);
                vInFileSpirV.read(reinterpret_cast<char *>(vShaderSPIRVSrc.data()), sizeof(unsigned int)*vLen);
            }
        } else {
            std::cout<<"Warning: shader cache file was corrupted: "<<(aShaderSourceDst + ".cache")<<std::endl;
        }

        vInFileSpirV.close();
    }

    if (vNeedToCompile) {
        vReturnValue = GLSLtoSPV(vStageFlags, vShaderSrc, vShaderSPIRVSrc);
        assert(vReturnValue);

        std::ofstream vOutFileSpirV(aShaderSourceDst + ".cache", std::ios::binary);
        assert(vOutFileSpirV.is_open());
        const uint32_t vSLen = vHash.length();
        vOutFileSpirV.write(reinterpret_cast<char const *>(&vSLen), sizeof(vSLen));
        vOutFileSpirV.write(vHash.c_str(), vHash.length());
        const uint32_t vLen = vShaderSPIRVSrc.size();
        vOutFileSpirV.write(reinterpret_cast<char const *>(&vLen), sizeof(vLen));
        vOutFileSpirV.write(reinterpret_cast<char const *>(vShaderSPIRVSrc.data()), sizeof(unsigned int)*vLen);


        vOutFileSpirV.close();
    }

    vModuleCreateInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
    vModuleCreateInfo.pNext = NULL;
    vModuleCreateInfo.flags = 0;
    vModuleCreateInfo.codeSize = vShaderSPIRVSrc.size() * sizeof(unsigned int);
    vModuleCreateInfo.pCode = vShaderSPIRVSrc.data();

    vResult = vkCreateShaderModule(aDevice, &vModuleCreateInfo, NULL,
        &aShaderStage.module);

    assert(vResult == VK_SUCCESS);

    glslang::FinalizeProcess();
}

void ArrakisShaderManagerVulkan::InitResources(TBuiltInResource& aResources) const
{
    
    aResources.maxLights = 32;
    aResources.maxClipPlanes = 6;
    aResources.maxTextureUnits = 32;
    aResources.maxTextureCoords = 32;
    aResources.maxVertexAttribs = 64;
    aResources.maxVertexUniformComponents = 4096;
    aResources.maxVaryingFloats = 64;
    aResources.maxVertexTextureImageUnits = 32;
    aResources.maxCombinedTextureImageUnits = 80;
    aResources.maxTextureImageUnits = 32;
    aResources.maxFragmentUniformComponents = 4096;
    aResources.maxDrawBuffers = 32;
    aResources.maxVertexUniformVectors = 128;
    aResources.maxVaryingVectors = 8;
    aResources.maxFragmentUniformVectors = 16;
    aResources.maxVertexOutputVectors = 16;
    aResources.maxFragmentInputVectors = 15;
    aResources.minProgramTexelOffset = -8;
    aResources.maxProgramTexelOffset = 7;
    aResources.maxClipDistances = 8;
    aResources.maxComputeWorkGroupCountX = 65535;
    aResources.maxComputeWorkGroupCountY = 65535;
    aResources.maxComputeWorkGroupCountZ = 65535;
    aResources.maxComputeWorkGroupSizeX = 1024;
    aResources.maxComputeWorkGroupSizeY = 1024;
    aResources.maxComputeWorkGroupSizeZ = 64;
    aResources.maxComputeUniformComponents = 1024;
    aResources.maxComputeTextureImageUnits = 16;
    aResources.maxComputeImageUniforms = 8;
    aResources.maxComputeAtomicCounters = 8;
    aResources.maxComputeAtomicCounterBuffers = 1;
    aResources.maxVaryingComponents = 60;
    aResources.maxVertexOutputComponents = 64;
    aResources.maxGeometryInputComponents = 64;
    aResources.maxGeometryOutputComponents = 128;
    aResources.maxFragmentInputComponents = 128;
    aResources.maxImageUnits = 8;
    aResources.maxCombinedImageUnitsAndFragmentOutputs = 8;
    aResources.maxCombinedShaderOutputResources = 8;
    aResources.maxImageSamples = 0;
    aResources.maxVertexImageUniforms = 0;
    aResources.maxTessControlImageUniforms = 0;
    aResources.maxTessEvaluationImageUniforms = 0;
    aResources.maxGeometryImageUniforms = 0;
    aResources.maxFragmentImageUniforms = 8;
    aResources.maxCombinedImageUniforms = 8;
    aResources.maxGeometryTextureImageUnits = 16;
    aResources.maxGeometryOutputVertices = 256;
    aResources.maxGeometryTotalOutputComponents = 1024;
    aResources.maxGeometryUniformComponents = 1024;
    aResources.maxGeometryVaryingComponents = 64;
    aResources.maxTessControlInputComponents = 128;
    aResources.maxTessControlOutputComponents = 128;
    aResources.maxTessControlTextureImageUnits = 16;
    aResources.maxTessControlUniformComponents = 1024;
    aResources.maxTessControlTotalOutputComponents = 4096;
    aResources.maxTessEvaluationInputComponents = 128;
    aResources.maxTessEvaluationOutputComponents = 128;
    aResources.maxTessEvaluationTextureImageUnits = 16;
    aResources.maxTessEvaluationUniformComponents = 1024;
    aResources.maxTessPatchComponents = 120;
    aResources.maxPatchVertices = 32;
    aResources.maxTessGenLevel = 64;
    aResources.maxViewports = 16;
    aResources.maxVertexAtomicCounters = 0;
    aResources.maxTessControlAtomicCounters = 0;
    aResources.maxTessEvaluationAtomicCounters = 0;
    aResources.maxGeometryAtomicCounters = 0;
    aResources.maxFragmentAtomicCounters = 8;
    aResources.maxCombinedAtomicCounters = 8;
    aResources.maxAtomicCounterBindings = 1;
    aResources.maxVertexAtomicCounterBuffers = 0;
    aResources.maxTessControlAtomicCounterBuffers = 0;
    aResources.maxTessEvaluationAtomicCounterBuffers = 0;
    aResources.maxGeometryAtomicCounterBuffers = 0;
    aResources.maxFragmentAtomicCounterBuffers = 1;
    aResources.maxCombinedAtomicCounterBuffers = 1;
    aResources.maxAtomicCounterBufferSize = 16384;
    aResources.maxTransformFeedbackBuffers = 4;
    aResources.maxTransformFeedbackInterleavedComponents = 64;
    aResources.maxCullDistances = 8;
    aResources.maxCombinedClipAndCullDistances = 8;
    aResources.maxSamples = 4;
    aResources.limits.nonInductiveForLoops = 1;
    aResources.limits.whileLoops = 1;
    aResources.limits.doWhileLoops = 1;
    aResources.limits.generalUniformIndexing = 1;
    aResources.limits.generalAttributeMatrixVectorIndexing = 1;
    aResources.limits.generalVaryingIndexing = 1;
    aResources.limits.generalSamplerIndexing = 1;
    aResources.limits.generalVariableIndexing = 1;
    aResources.limits.generalConstantMatrixVectorIndexing = 1;
}

EShLanguage ArrakisShaderManagerVulkan::FindLanguage(VkShaderStageFlagBits aShaderType) const
{
    switch (aShaderType) {
    case VK_SHADER_STAGE_VERTEX_BIT:
        return EShLangVertex;

    case VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT:
        return EShLangTessControl;

    case VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT:
        return EShLangTessEvaluation;

    case VK_SHADER_STAGE_GEOMETRY_BIT:
        return EShLangGeometry;

    case VK_SHADER_STAGE_FRAGMENT_BIT:
        return EShLangFragment;

    case VK_SHADER_STAGE_COMPUTE_BIT:
        return EShLangCompute;

    default:
        return EShLangVertex;
    }
}

bool ArrakisShaderManagerVulkan::GLSLtoSPV(const VkShaderStageFlagBits aShaderType, const char* aShaderSrc, std::vector<unsigned>& aSPIRV) const
{
    glslang::TProgram& vProgram = *new glslang::TProgram;

    const char *vShaderStrings[1];
    TBuiltInResource vResources;

    InitResources(vResources);

    // Enable SPIR-V and Vulkan rules when parsing GLSL
    EShMessages vMessages = (EShMessages)(EShMsgSpvRules | EShMsgVulkanRules);

    EShLanguage stage = FindLanguage(aShaderType);
    glslang::TShader *vShader = new glslang::TShader(stage);

    vShaderStrings[0] = aShaderSrc;
    vShader->setStrings(vShaderStrings, 1);

    if (!vShader->parse(&vResources, 100, false, vMessages)) {
        puts(vShader->getInfoLog());
        puts(vShader->getInfoDebugLog());
        return false; // something didn't work
    }

    vProgram.addShader(vShader);

    //
    // Program-level processing...
    //

    if (!vProgram.link(vMessages)) {
        puts(vShader->getInfoLog());
        puts(vShader->getInfoDebugLog());
        return false;
    }

    glslang::GlslangToSpv(*vProgram.getIntermediate(stage), aSPIRV);

    return true;
}
