#pragma once

#include <vector>

#include "DescriptorWrite.h"
#include "Pipeline.h"

//class Pipeline;
class DescriptorSet;
class PipelineLayout;

class CommandBuffer
{
  public:
    enum BufferUsageType
    {
        SINGLE_TIME,
        RENDER_PASS_CONTINUE,
        SIMULTANEOUS
    };
    virtual ~CommandBuffer() = default;

    //This operation blocks other threads using the same queue
    //Finish recording should be called shortly after starting to record
    virtual void StartRecording(BufferUsageType aType) = 0;
    virtual void FinishRecording() = 0;
    virtual void Clear() = 0;

    virtual void BindPipeline(Pipeline* aPipeline) = 0;
    virtual void BindDescriptorSets(PipelineLayout* aPipelineLayout,
                                    const std::vector<DescriptorSet*>& aDescriptorSets,
                                    Pipeline::PipelineType aBindPoint,
                                    const DescriptorWrite* aWrite = nullptr) = 0;
    virtual void Dispatch(uint32_t aGroupCountX, uint32_t aGroupCountY, uint32_t aGroupCountZ) = 0;

    void setDescriptorWrite(DescriptorWrite* aDescriptorWrite) {  //TODO: do something better
        mDescriptorWrite = aDescriptorWrite;
    }

  protected:
    DescriptorWrite* mDescriptorWrite = nullptr;
    void UpdateBuffers() {
        if (mDescriptorWrite != nullptr)
            mDescriptorWrite->Write();
    }

  private:
};