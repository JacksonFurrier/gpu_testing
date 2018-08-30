#pragma once

#include <vector>
#include "RHI/Public/ArrakisPipelineLayout.h"
#include "RHI/Public/ArrakisShaderStageInfo.h"

class ArrakisPipeline
{
  public:
    enum PipelineType
    {
        GRAPHICSPIPELINE = 0,
        COMPUTEPIPELINE = 1
    };

    ArrakisPipeline(PipelineType aType) : mType(aType){};
    virtual ~ArrakisPipeline() {}

    PipelineType GetType() const { return mType; }

  private:
    PipelineType mType;
};