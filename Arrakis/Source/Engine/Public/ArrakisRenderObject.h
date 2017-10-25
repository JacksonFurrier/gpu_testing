#pragma once
#include "ArrakisThreadingBase.h"

class ArrakisRenderObject : public ArrakisRunnable{
public:    
    virtual void Render() = 0;  //is this a good idea?
    virtual void Present() = 0; //is this a good idea?

    virtual ~ArrakisRenderObject(){}
protected:
    
};