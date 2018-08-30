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

    virtual ~ArrakisWindow() = default;
    virtual const char* const* GetRequiredExtensions() const = 0;
    virtual uint32_t GetRequiredExtensionCount() const = 0;
    virtual bool HandleEvents() = 0;  //return true to Quit

    ArrakisRHIContext* mContext;

    uint32_t GetWidth() const { return mWidth; }
    uint32_t GetHeight() const { return mHeight; }

  protected:
    virtual void InitWindow(const char* aName, uint32_t aWidth, uint32_t aHeight) = 0;

    uint32_t mWidth;
    uint32_t mHeight;
    const char* mName;
};