#pragma once
#include <cstdint>

namespace threadstate{//change me to strongly typed c++11 enum
    enum STATE //Later we will need more complex state definition
    {
        INIT,
        IDLE,
        STEP,
        DRAW,
        COMPUTE
    };
};


namespace threadpriority{//change to strongly typed c++11 enum
    enum PRIORITY
    {
        NORMAL,
        ABOVENORMAL,
        BELOWNORMAL,
        HIGHEST
    };
};


class ArrakisRunnable{
public:
    virtual bool Init()
    {
        return true;
    }

    virtual uint32_t Run() = 0;

    virtual void Stop()
    {       
    }

    virtual ~ArrakisRunnable()
    {        
    }

};


class ArrakisThread{
public:
    ArrakisThread();

    virtual void Tick() = 0; //later we will be needed

    virtual ~ArrakisThread()
    {
    }

private:
    ArrakisRunnable* mRunnable;
};


class ArrakisRunnableThread{
public:
    ArrakisRunnableThread();

    virtual bool Create();

    virtual void Start() = 0;
    virtual void Stop() = 0;

public:
    virtual ~ArrakisRunnableThread()
    {
    }

protected:
    ArrakisRunnable* mRunnable;
};


class ArrakisThreadPool{
public:   
    virtual bool Create(const uint32_t aThreadCount) = 0;

    virtual void Start() = 0;
    virtual void Stop() = 0;

    //further non-default functionality
    virtual void AddWork() = 0;
public:
    virtual ~ArrakisThreadPool(){}   

public:
    static ArrakisThreadPool* Allocate();
};
