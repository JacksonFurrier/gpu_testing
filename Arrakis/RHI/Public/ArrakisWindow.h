#pragma once
#include "RHI/arrakisrhi_export.h"
#include <stdint.h>

class ArrakisRHIContext;
class ARRAKISRHI_EXPORT ArrakisWindow
{
  public:
    ArrakisWindow();

    ArrakisWindow(const char* aName, uint32_t aWidth, uint32_t aHeight);

    //swap buffers functionality needed?

    virtual ~ArrakisWindow();

    ArrakisRHIContext* mContext;
    void* mWindowHandle;

  protected:
    void InitWindow(const char* aName, uint32_t aWidth, uint32_t aHeight);

    uint32_t mWidht;
    uint32_t mHeight;
    const char* mName;
};