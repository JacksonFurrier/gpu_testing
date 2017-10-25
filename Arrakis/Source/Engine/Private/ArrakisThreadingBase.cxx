#include "ArrakisThreadingBase.h"

#include <vector>
#include <thread>


class ArrakisThreadPoolBase : public ArrakisThreadPool
{
public:
    ArrakisThreadPoolBase() : mThreads(0)
    {
    }

    bool Create(const uint32_t aThreadCount) override
    {
        mThreads.resize(aThreadCount); //later will need to check the success of creation of a thread
        return true;
    }

    void Start() override
    {
        for (auto& vThread : mThreads)
            vThread->Start();
    }

    void Stop() override
    {
        for (auto& vThread : mThreads)
            vThread->Stop();
    }

    void AddWork() override
    {
        return;
    }

protected:
    std::vector<ArrakisRunnableThread*> mThreads; //later we need to change this 
};


ArrakisRunnableThread::ArrakisRunnableThread()
    : mRunnable(nullptr)
{
}

bool ArrakisRunnableThread::Create()
{
    return true;
}

ArrakisThreadPool* ArrakisThreadPool::Allocate()
{
    return new ArrakisThreadPoolBase;
}
