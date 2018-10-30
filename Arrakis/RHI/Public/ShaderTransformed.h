#pragma once

#include <memory>

#include "RHI/Public/FrameGraphResource.h"

enum class ShaderStage : uint8_t
{
    VERTEX,
    TESSELATION_CONTROL,
    TESSELATION_EVALUATION,
    GEOMETRY,
    FRAGMENT,
    COMPUTE
};

struct spirv_cross_shader;
class ShaderTransformed : public FrameGraphResource
{
  public:
    using tCrossShader = spirv_cross_shader;

    using tPCrossShader = std::shared_ptr<tCrossShader>;
    using tConstPCrossShader = std::shared_ptr<const tCrossShader>;

    ShaderTransformed(ShaderStage aShaderStage, const uint32_t aBindingCount,
                             const char* const aPath)
      : mStage(aShaderStage), mBindingCount(aBindingCount), mPath(aPath){};  //TODO
    ShaderTransformed() = delete;

    virtual void Execute() = 0;
    virtual FrameGraphResource* GetInput() const = 0;
    virtual FrameGraphResource* GetOutput() const = 0;
    virtual FrameGraphResource* GetInout() const = 0;

    //virtual void SetInput(FrameGraphResource* aResource) = 0;
    //virtual void SetOutput(FrameGraphResource* aResource) = 0;

    ShaderStage GetStage() const { return mStage; }
    tConstPCrossShader GetShader() const { return mShader; }

    const char* const GetPath() const { return mPath; }

    const uint32_t mBindingCount;

  private:
    tPCrossShader mShader;
    const ShaderStage mStage;
    const char* const mPath;
};
