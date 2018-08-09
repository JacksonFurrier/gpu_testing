#pragma once

#include <vector>
#include <memory>

class ArrakisFrameGraph;
class ArrakisFrameGraphResource;
class ArrakisFrameGraphMutableResource;
class ArrakisShaderTransformed;
class ArrakisFrameGraphExecutorImpl;

class ArrakisFrameGraphExecutor
{
public:
    using tPtr = std::shared_ptr<ArrakisFrameGraphExecutorImpl>;
    using tConstPtr = std::shared_ptr<const ArrakisFrameGraphExecutorImpl>;

    ArrakisFrameGraphExecutor();
    ArrakisFrameGraphExecutor& operator=(const ArrakisFrameGraphExecutor&) = delete;
    ArrakisFrameGraphExecutor(const ArrakisFrameGraphExecutor&) = delete;

    //compile ArrakisFrameGraph
    void Execute(const ArrakisFrameGraph& aFrameGraph);

private:
    tPtr mImpl;
};