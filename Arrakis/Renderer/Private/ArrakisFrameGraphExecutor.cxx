#include "Renderer/Public/ArrakisFrameGraphExecutor.h"

#include "RHI/Public/ArrakisCommandQueue.h"

class ArrakisFrameGraphExecutorImpl
{
  public:
    ArrakisFrameGraphExecutorImpl() {}

    void Execute(const ArrakisFrameGraph& aFrameGraph, ArrakisCommandQueue* aQueue) {}
};

ArrakisFrameGraphExecutor::ArrakisFrameGraphExecutor()
  : mImpl(std::make_shared<ArrakisFrameGraphExecutorImpl>()) {
}

void ArrakisFrameGraphExecutor::Execute(const ArrakisFrameGraph& aFrameGraph,
                                        ArrakisCommandQueue* aQueue) {
    mImpl->Execute(aFrameGraph, aQueue);
}
