#include "RHI/Public/ArrakisWindow.h"

#include <iostream>

//#if defined(ARRAKIS_SDL2)
#include "SDL.h"
//#else
//    #error "Window Handling API is not present!"
//#endif

ArrakisWindow::ArrakisWindow() {
}

ArrakisWindow::ArrakisWindow(const char* aName, uint32_t aWidth, uint32_t aHeight)
  : mName(aName), mWidht(aWidth), mHeight(aHeight) {
    InitWindow(aName, aWidth, aHeight);
}

void ArrakisWindow::InitWindow(const char* aName, uint32_t aWidth,
                               uint32_t aHeight)  //propagate error up laters
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return;
    }

    mWindowHandle = SDL_CreateWindow(aName, 0, 0, aWidth, aHeight, SDL_INIT_VIDEO);
    if (mWindowHandle == nullptr) {
        std::cerr << "Initialization of window handler not working" << std::endl;
        SDL_Quit();
        return;
    }
}
//support only-SDL

ArrakisWindow::~ArrakisWindow() {
    SDL_DestroyWindow(static_cast<SDL_Window*>(mWindowHandle));
    SDL_Quit();
}