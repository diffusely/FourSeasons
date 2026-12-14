#include "Window.h"
#include <iostream>

bool Window::Create(Window &window, const char *title, int width, int height)
{
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    
    window.handle = SDL_CreateWindow(title, width, height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

    if (!window.handle) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        return false;
    }

    window.context = SDL_GL_CreateContext(window.handle);
    if (!window.context) {
        SDL_Log("OpenGL context creation failed: %s", SDL_GetError());

        SDL_DestroyWindow(window.handle);
        window.handle = nullptr;

        return false;
    }

    if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress)) {
        std::cerr << "GLAD: Failed to load OpenGL functions\n";
        Destroy(window);
        return false;
    }
    SDL_Log("OpenGL: %s", (const char*)glGetString(GL_VERSION));

    window.width = width;
    window.height = height;

    SDL_Log("Window created successfully");
    SDL_GL_SetSwapInterval(1);
    return true;
}

void Window::Destroy(Window &window)
{
    if (window.context) {
        SDL_GL_DestroyContext(window.context);
        window.context = nullptr;
    }

    if (window.handle) {
        SDL_DestroyWindow(window.handle);
        window.handle = nullptr;
    }
}

void Window::SwapBuffers(Window &window)
{
    SDL_GL_SwapWindow(window.handle);
}
