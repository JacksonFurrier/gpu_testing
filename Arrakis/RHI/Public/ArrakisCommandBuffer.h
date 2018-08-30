#pragma once

#include <vector>

#include "ArrakisDescriptorWrite.h"
#include "ArrakisPipeline.h"

//class ArrakisPipeline;
class ArrakisDescriptorSet;
class ArrakisPipelineLayout;

class ArrakisCommandBuffer
{
  public:
    enum BufferUsageType
    {
        SINGLE_TIME,
        RENDER_PASS_CONTINUE,
        SIMULTANEOUS
    };
    virtual ~ArrakisCommandBuffer() = default;

    //This operation blocks other threads using the same queue
    //Finish recording should be called shortly after starting to record
    virtual void StartRecording(BufferUsageType aType) = 0;
    virtual void FinishRecording() = 0;
    virtual void Clear() = 0;

    virtual void BindPipeline(ArrakisPipeline* aPipeline) = 0;
    virtual void BindDescriptorSets(ArrakisPipelineLayout* aPipelineLayout,
                                    const std::vector<ArrakisDescriptorSet*>& aDescriptorSets,
                                    ArrakisPipeline::PipelineType aBindPoint,
                                    const ArrakisDescriptorWrite* aWrite = nullptr) = 0;
    virtual void Dispatch(uint32_t aGroupCountX, uint32_t aGroupCountY, uint32_t aGroupCountZ) = 0;

    void setDescriptorWrite(ArrakisDescriptorWrite* aDescriptorWrite) {  //TODO: do something better
        mDescriptorWrite = aDescriptorWrite;
    }

  protected:
    ArrakisDescriptorWrite* mDescriptorWrite = nullptr;
    void UpdateBuffers() {
        if (mDescriptorWrite != nullptr)
            mDescriptorWrite->Write();
    }

  private:
};