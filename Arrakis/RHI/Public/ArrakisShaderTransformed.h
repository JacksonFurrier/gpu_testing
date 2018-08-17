#pragma once

#include <memory>

#include "RHI/Public/ArrakisFrameGraphResource.h"

enum class ArrakisShaderStage : uint8_t
{
    VERTEX,
    TESSELATION_CONTROL,
    TESSELATION_EVALUATION,
    GEOMETRY,
    FRAGMENT,
    COMPUTE
};

struct spirv_cross_shader;
class ArrakisShaderTransformed : public ArrakisFrameGraphResource
{
  public:
    using tCrossShader = spirv_cross_shader;

    using tPCrossShader = std::shared_ptr<tCrossShader>;
    using tConstPCrossShader = std::shared_ptr<const tCrossShader>;

    ArrakisShaderTransformed(ArrakisShaderStage aShaderStage, const uint32_t aBindingCount,
                             const char* const aPath)
      : mStage(aShaderStage), mBindingCount(aBindingCount), mPath(aPath){};  //TODO
    ArrakisShaderTransformed() = delete;

    virtual void Execute() = 0;
    virtual ArrakisFrameGraphResource* GetInput() const = 0;
    virtual ArrakisFrameGraphResource* GetOutput() const = 0;
    virtual ArrakisFrameGraphResource* GetInout() const = 0;

    //virtual void SetInput(ArrakisFrameGraphResource* aResource) = 0;
    //virtual void SetOutput(ArrakisFrameGraphResource* aResource) = 0;

    ArrakisShaderStage GetStage() const { return mStage; }
    tConstPCrossShader GetShader() const { return mShader; }

    const char* const GetPath() const { return mPath; }

    const uint32_t mBindingCount;

  private:
    tPCrossShader mShader;
    const ArrakisShaderStage mStage;
    const char* const mPath;
};
