#pragma once

#include <memory>
#include <vector>

class ArrakisFrameGraph;
class ArrakisFrameGraphResource;
class ArrakisFrameGraphMutableResource;
class ArrakisShaderTransformed;
class ArrakisFrameGraphExecutorImpl;
class ArrakisCommandQueue;

class ArrakisFrameGraphExecutor
{
  public:
    using tPtr = std::shared_ptr<ArrakisFrameGraphExecutorImpl>;
    using tConstPtr = std::shared_ptr<const ArrakisFrameGraphExecutorImpl>;

    ArrakisFrameGraphExecutor();
    ArrakisFrameGraphExecutor& operator=(const ArrakisFrameGraphExecutor&) = delete;
    ArrakisFrameGraphExecutor(const ArrakisFrameGraphExecutor&) = delete;

    //compile ArrakisFrameGraph
    void Execute(const ArrakisFrameGraph& aFrameGraph, ArrakisCommandQueue* aQueue);

  private:
    tPtr mImpl;
};