#pragma once
#include "Platform/SDLContext.h"
#include "Platform/Window.h"

#include <SDL3/SDL.h>
#include <glad/gl.h>

struct Application
{
    SDLContext sdl;
    Window window;
    bool running = false;

    static bool Init(Application& app);
    static void Run(Application& app);
    static void Shutdown(Application& app);
    static void ProcessEvents(Application& app);
    static void Render(Application& app);
};