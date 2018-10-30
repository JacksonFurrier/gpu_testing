#pragma once

#include <memory>
#include <vector>

class FrameGraph;
class FrameGraphResource;
class FrameGraphMutableResource;
class ShaderTransformed;
class FrameGraphExecutorImpl;
class CommandQueue;

class FrameGraphExecutor
{
  public:
    using tPtr = std::shared_ptr<FrameGraphExecutorImpl>;
    using tConstPtr = std::shared_ptr<const FrameGraphExecutorImpl>;

    FrameGraphExecutor();
    FrameGraphExecutor& operator=(const FrameGraphExecutor&) = delete;
    FrameGraphExecutor(const FrameGraphExecutor&) = delete;

    //compile FrameGraph
    void Execute(const FrameGraph& aFrameGraph, CommandQueue* aQueue);

  private:
    tPtr mImpl;
};