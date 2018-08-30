#include "RHI/Public/ArrakisWindow.h"

//#if defined(ARRAKIS_SDL2)
//#include "SDL.h"
//#else
//    #error "Window Handling API is not present!"
//#endif

ArrakisWindow::ArrakisWindow() {
}

ArrakisWindow::ArrakisWindow(const char* aName, uint32_t aWidth, uint32_t aHeight)
  : mName(aName), mWidth(aWidth), mHeight(aHeight) {
}

//support only-SDL
