#pragma once

#include <SDL3/SDL.h>

struct SDLContext
{
    bool initialized = false;

    static bool Create(SDLContext& context);
    static void Destroy(SDLContext& context);
};
