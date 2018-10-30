#pragma once

#include <vector>
#include "RHI/Public/PipelineLayout.h"
#include "RHI/Public/ShaderStageInfo.h"

class Pipeline
{
  public:
    enum PipelineType
    {
        GRAPHICSPIPELINE = 0,
        COMPUTEPIPELINE = 1
    };

    Pipeline(PipelineType aType) : mType(aType){};
    virtual ~Pipeline() {}

    PipelineType GetType() const { return mType; }

  private:
    PipelineType mType;
};