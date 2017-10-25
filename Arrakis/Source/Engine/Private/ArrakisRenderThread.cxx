#include "ArrakisRenderThread.h"
#include <vector>

//implementation comes here

class ArrakisRenderThreadPoolBase : public ArrakisRenderThreadPool
{
public:
    bool Create(const uint32_t aThreadCount) override
    {
        mThreads.resize(aThreadCount);
        for (auto& vThread : mThreads)
            vThread = new ArrakisRenderThread;
        return true;
    }

    void Start() override
    {
        for (auto vThread : mThreads)
            vThread->Run();
    }

    void Stop() override
    {
        for (auto vThread : mThreads)
            vThread->Stop();
    }

    void AddWork() override
    {

    }

protected:
    std::vector<ArrakisRenderThread*> mThreads;
};

ArrakisRenderThreadPool* ArrakisRenderThreadPool::Allocate()
{
    return new ArrakisRenderThreadPoolBase;
}
