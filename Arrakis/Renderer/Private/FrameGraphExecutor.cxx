#include "Renderer/Public/FrameGraphExecutor.h"

#include "RHI/Public/CommandQueue.h"

class FrameGraphExecutorImpl
{
  public:
    FrameGraphExecutorImpl() {}

    void Execute(const FrameGraph& aFrameGraph, CommandQueue* aQueue) {}
};

FrameGraphExecutor::FrameGraphExecutor()
  : mImpl(std::make_shared<FrameGraphExecutorImpl>()) {
}

void FrameGraphExecutor::Execute(const FrameGraph& aFrameGraph,
                                        CommandQueue* aQueue) {
    mImpl->Execute(aFrameGraph, aQueue);
}
