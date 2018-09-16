#include "SDL.h"
#include "SDL_vulkan.h"

SDL_Window * SDLCALL SDL_CreateWindow(const char *title, int x, int y, int w,
                                                      int h, Uint32 flags)
                                                      {throw "Unsupported";}
void SDLCALL SDL_DestroyWindow(SDL_Window * window){throw "Unsupported";}

const char * SDL_GetError(){throw "Unsupported";}

int SDLCALL SDL_Init(Uint32 flags){throw "Unsupported";}

int SDLCALL SDL_PollEvent(SDL_Event * event){throw "Unsupported";}

void SDLCALL SDL_Quit(void){throw "Unsupported";}

SDL_bool SDLCALL SDL_Vulkan_CreateSurface(SDL_Window *window,
												VkInstance instance,
												VkSurfaceKHR* surface){throw "Unsupported";}

SDL_bool SDLCALL SDL_Vulkan_GetInstanceExtensions(SDL_Window *window,
														unsigned int *pCount,
														const char **pNames){throw "Unsupported";}