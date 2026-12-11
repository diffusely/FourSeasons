#include "SDLContext.h"
#include <iostream>

bool SDLContext::Create(SDLContext &context)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
        return false;
    }

    context.initialized = true;
    SDL_Log("SDL initialized successfully");
    return true;
}

void SDLContext::Destroy(SDLContext &context)
{
    if (!context.initialized)
        return;

    SDL_Quit();
    context.initialized = false;
    SDL_Log("SDL shutdown successfully");
}
