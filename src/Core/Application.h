#pragma once
#include "Platform/SDLContext.h"
#include "Platform/Window.h"

#include "Graphics/Shader.h"
#include "Graphics/VAO.h"
#include "Graphics/VBO.h"
#include "Graphics/EBO.h"

#include "Graphics/GLError.h"
#include "Graphics/Texture.h"

#include "Graphics/Camera.h"

#include <SDL3/SDL.h>
#include <glad/gl.h>

struct Application
{
    // App
    SDLContext sdl;
    Window window;
    bool running = false;

    // GL
    Shader shader;
    Texture texture;
    Texture snow;
    VAO vao;
    VBO vbo;
    EBO ebo;

    // Camera
    Camera camera;

    // Time
    Uint64 lastTime = 0;

    static bool Init(Application& app);
    static void Run(Application& app);
    static void Shutdown(Application& app);
    static void ProcessEvents(Application& app);
    static void Render(Application& app);
    static void Update(Application& app, float dt);
};