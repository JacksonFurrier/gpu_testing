#include "ArrakisWindow.h"
#include <iostream>

#if defined(ARRAKIS_SDL)
    #include <ThirdParty/SDL/SDL.H> //or smt
#else
    #error "Window Handling API is not present!"
#endif

ArrakisWindow::ArrakisWindow()
{

}

ArrakisWindow::ArrakisWindow(const char* aName, uint32_t aWidth, uint32_t aHeight) :
    mName(aName),
    mWidht(aWidth),
    mHeight(aHeight)
{
    InitWindow(aName, aWidth, aHeight);
}


void ArrakisWindow::InitWindow(const char* aName, uint32_t aWidth, uint32_t aHeight) //propagate error up laters
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
	    std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
	    return;
    }

    mWindowHandle = SDL_CREATEWindow(aName, 0, 0, aWidth, aHeight, SDL_WINDOW_SHOW);
    if(mWindowHandle == nullptr)
    {
        std::cerr << "Initialization of window handler not working" << std::endl;
        SDL_Quit();
        return;
    }
}
//support only-SDL


ArrakisWindow::~ArrakisWindow()
{
    SDL_DestroyWindow(mWindow);
    SDL_Quit();
}