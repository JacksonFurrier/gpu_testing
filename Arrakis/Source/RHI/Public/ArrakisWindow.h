#pragma once
#include <stdint.h>

class ArrakisRHIContext;
class ArrakisWindow
{
public:

    ArrakisWindow(){}

    ArrakisWindow(const char* aName, uint32_t aWidth, uint32_t aHeight) :
        mName(aName),
        mWidht(aWidth),
        mHeight(aHeight)
    {
    }

    //swap buffers functionality needed?

    virtual ~ArrakisWindow() = default;

    ArrakisRHIContext* mContext;
    void* mWindowHandle;

protected:
    uint32_t mWidht;
    uint32_t mHeight;
    const char* mName;
}