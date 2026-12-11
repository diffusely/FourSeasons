#pragma once

#include <glad/gl.h>
#include <SDL3/SDL.h>

struct Window
{
    SDL_Window* handle = nullptr;
    SDL_GLContext context = nullptr;

    int width = 0;
    int height = 0;

    static bool Create(Window& window, const char *title, int width, int height);
    static void Destroy(Window& window);
    static void SwapBuffers(Window& window);
};
