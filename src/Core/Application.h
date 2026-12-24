#pragma once
#include "Platform/SDLContext.h"
#include "Platform/Window.h"

#include "Graphics/Shader.h"
#include "Graphics/VAO.h"
#include "Graphics/VBO.h"
#include "Graphics/EBO.h"

#include "Graphics/UBO.h"
#include "Graphics/FrameData.h"

#include "Graphics/GLError.h"
#include "Graphics/Texture.h"

#include "Graphics/Camera.h"
#include "Graphics/Mesh.h"

#include "Debug/DebugUI.h"

#include "World/Terrain.h"
#include "World/WorldClock.h"
#include "World/Environment.h"
#include "World/Sky.h"
#include "World/Water.h"

#include "Graphics/Framebuffer.h"
#include "Graphics/PostProcess.h"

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
    Texture sand;
    Texture rock;

    Terrain terrain;
    UBO frameUBO;
    // Camera
    Camera camera;

    // Time
    Uint64 lastTime = 0;

    // UI
    DebugUI ui;
    bool cursorVisible = false;
    bool wireframe = false;
    float snowAmount = 0.0f;

    // World
    WorldClock clock;
    Environment env;
    Sky sky;
    Water water;

    // Framebuffer
    Framebuffer sceneFB;
    PostProcess post;
    float exposure = 1.5f;

    // Functions
    static bool Init(Application& app);
    static void Run(Application& app);
    static void Shutdown(Application& app);
    static void ProcessEvents(Application& app);
    static void Render(Application& app);
    static void Update(Application& app, float dt);
};