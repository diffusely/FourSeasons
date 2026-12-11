#include "Application.h"

bool Application::Init(Application &app)
{
    if (!SDLContext::Create(app.sdl))
        return false;

    if (!Window::Create(app.window, "FourSeasons", 800, 600)) {
        SDLContext::Destroy(app.sdl);
        return false;
    }

    app.running = true;
    return true;
}

void Application::Run(Application &app)
{
    while (app.running) {

        Application::ProcessEvents(app);
        Application::Render(app);

        Window::SwapBuffers(app.window);
    }

    Application::Shutdown(app);
}

void Application::Shutdown(Application &app)
{
    Window::Destroy(app.window);
    SDLContext::Destroy(app.sdl);
}

void Application::ProcessEvents(Application &app)
{
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT)
            app.running = false;
            
        if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
            app.window.width = event.window.data1;
            app.window.height = event.window.data2;
            glViewport(0, 0, app.window.width, app.window.height);
            SDL_Log("Resized: %d x %d", app.window.width, app.window.height);
        }
    }
}

void Application::Render(Application &app)
{
    glClearColor(0.1f, 0.2f, 0.4f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
