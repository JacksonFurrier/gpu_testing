#include "ArrakisFrameGraphExecutor.h"

class ArrakisFrameGraphExecutorImpl
{
public:
    ArrakisFrameGraphExecutorImpl()
    {
    }

    void Execute(const ArrakisFrameGraph& aFrameGraph)
    {
        
    }
};



ArrakisFrameGraphExecutor::ArrakisFrameGraphExecutor()
    : mImpl(std::make_shared<ArrakisFrameGraphExecutorImpl>())
{
}

void ArrakisFrameGraphExecutor::Execute(const ArrakisFrameGraph& aFrameGraph)
{
    mImpl->Execute(aFrameGraph);
}
