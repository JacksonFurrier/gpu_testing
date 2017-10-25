#pragma once
#include "ArrakisThreadingBase.h"
//here comes the interface

class ArrakisRenderThread : public ArrakisRunnable{
public:

    ArrakisRenderThread() : mRunnable(nullptr)
    {
    }

    uint32_t Run()
    {
        return 0;
    }

private:
    ArrakisRunnable* mRunnable;
};



class ArrakisRenderThreadPool{
public:
    virtual bool Create(const uint32_t aThreadCount) = 0;

    virtual void Start() = 0;
    virtual void Stop() = 0;

    //further non-default functionality
    virtual void AddWork() = 0;
public:
    virtual ~ArrakisRenderThreadPool(){}

public:
    static ArrakisRenderThreadPool* Allocate();
};