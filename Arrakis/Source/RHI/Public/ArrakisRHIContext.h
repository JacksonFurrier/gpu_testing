#pragma once
#include <arrakisrhi_export.h>

//enum types for context
class ArrakisComputeContext;
class ArrakisRenderContext;
class ArrakisWindow;

//same as glfw context and mix-in parallel primitives and functionality
class ARRAKISRHI_EXPORT ArrakisRHIContext
{
public:
    ArrakisRHIContext();
    ~ArrakisRHIContext() = default;
    
protected:
    ArrakisComputeContext* mCompute;
    ArrakisRenderContext* mRender;
};

__forceinline ArrakisWindow* CreateWindow(uint32_t aWidth, uint32_t aHeight, const char* aTitle, void* aWindow)
{
    return RHICreateWindow(aWidth, aHeight, aTitle, aWindow);
}

__forceinline void MakeContext(ArrakisWindow* aWindow)
{
    return RHISetContext(aWindow); //simplification Context can contain render or compute caps too
}

__forceinline void ArrakisDispatchComputeShader() 
{
    
}