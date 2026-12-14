#include "Application.h"
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include <cmath>

bool Application::Init(Application &app)
{
    if (!SDLContext::Create(app.sdl))
        return false;

    if (!Window::Create(app.window, "FourSeasons", 800, 600)) {
        SDLContext::Destroy(app.sdl);
        return false;
    }

    bool ok = Shader::CreateFromFiles(app.shader, "shaders/basic.vert", "shaders/basic.frag");
    if (!ok) {
        Application::Shutdown(app);
        return false;
    }

    if (!Texture::Create(app.texture, "assets/textures/grass.png")) {
        Application::Shutdown(app);
        return false;
    }

    if (!Texture::Create(app.snow, "assets/textures/snow.png")) {
        Application::Shutdown(app);
        return false;
    }

    std::vector<float> vertices{
        // Front
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f, 1.0f,

        // Back
         0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f,  1.0f, 1.0f,

        // Left
        -0.5f, -0.5f, -0.5f,  -1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  -1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  -1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  -1.0f, 0.0f, 0.0f,  1.0f, 1.0f,

        // Right
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,

        // Top
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 1.0f,

        // Bottom
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f,  1.0f, 1.0f
    };

    std::vector<GLuint> indices{
         0,  1,  3,   0,  3,  2,  // Front
         4,  5,  7,   4,  7,  6,  // Back
         8,  9, 11,   8, 11, 10,  // Left
        12, 13, 15,  12, 15, 14,  // Right
        16, 17, 19,  16, 19, 18,  // Top
        20, 21, 23,  20, 23, 22   // Bottom
    };

    Mesh::Create(app.cube, vertices, indices);


    app.running = true;

    // SDl
    SDL_SetWindowRelativeMouseMode(app.window.handle, true);

    // GL
    glEnable(GL_DEPTH_TEST);

    // Time
    app.lastTime = SDL_GetTicksNS();

    // UI
    DebugUI::Create(app.ui, app.window);

    CheckGLError("Init");
    return true;
}

void Application::Run(Application &app)
{
    while (app.running) {
        Uint64 now = SDL_GetTicksNS();
        float dt = (now - app.lastTime) / 1e9f;
        app.lastTime = now;

        Application::ProcessEvents(app);

        Application::Update(app, dt);
        Application::Render(app);

        Window::SwapBuffers(app.window);
    }

    Application::Shutdown(app);
}

void Application::Shutdown(Application &app)
{
    DebugUI::Destroy(app.ui);
    Shader::Destroy(app.shader);
    Texture::Destroy(app.texture);
    Texture::Destroy(app.snow);
    Mesh::Destroy(app.cube);

    Window::Destroy(app.window);
    SDLContext::Destroy(app.sdl);
}

void Application::ProcessEvents(Application &app)
{
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        ImGui_ImplSDL3_ProcessEvent(&event);

        if (event.type == SDL_EVENT_QUIT)
            app.running = false;
            
        if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
            app.window.width = event.window.data1;
            app.window.height = event.window.data2;
            glViewport(0, 0, app.window.width, app.window.height);
            SDL_Log("Resized: %d x %d", app.window.width, app.window.height);
        }

        if (event.type == SDL_EVENT_MOUSE_MOTION && !app.cursorVisible)
            Camera::Look(app.camera, event.motion.xrel, event.motion.yrel);

        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
            app.running = false;

        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_TAB) {
            app.cursorVisible = !app.cursorVisible;
            SDL_SetWindowRelativeMouseMode(app.window.handle, !app.cursorVisible);
        }
    }
}

void Application::Render(Application &app)
{
    if (app.window.height == 0)
        return;

    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (app.wireframe)
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    Shader::Bind(app.shader);
    Texture::Bind(app.texture, 0);
    Texture::Bind(app.snow, 1);

    Shader::SetInt(app.shader, "uTexture", 0);
    float time = SDL_GetTicks() / 1000.0f;

    Shader::SetInt(app.shader, "uSnow", 1);
    Shader::SetFloat(app.shader, "uSnowAmount", app.snowAmount);

    float aspect = (float)app.window.width / (float)app.window.height;

    glm::mat4 view = Camera::GetView(app.camera);
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);

    Shader::SetMat4(app.shader, "uView", view);
    Shader::SetMat4(app.shader, "uProjection", projection);

    float angle = glm::radians(app.sunAngle);
    glm::vec3 sunDir = glm::normalize(glm::vec3(std::cos(angle), std::sin(angle), 0.3f));

    Shader::SetVec3(app.shader, "uSunDir", sunDir);
    Shader::SetVec3(app.shader, "uSunColor", app.sunColor);
    Shader::SetVec3(app.shader, "uCameraPos", app.camera.position);
    Shader::SetFloat(app.shader, "uAmbient", app.ambient);

    std::vector<glm::vec3> positions{
        { 0.0f, 0.0f,  0.0f},
        { 2.0f, 0.5f, -3.0f},
        {-2.0f, 1.0f, -5.0f},
        { 1.0f, -1.0f, -8.0f}
    };

    for (const glm::vec3& position : positions) {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), position);
        model = glm::rotate(model, 0.f, glm::normalize(glm::vec3(0.5f, 1.0f, 0.0f)));

        Shader::SetMat4(app.shader, "uModel", model);
        Mesh::Draw(app.cube);
    }

    DebugUI::Begin();
    ImGui::Begin("Debug");
    ImGui::Text("FPS: %.0f", ImGui::GetIO().Framerate);
    ImGui::Text("Camera: %.1f %.1f %.1f", app.camera.position.x, 
                                          app.camera.position.y, 
                                          app.camera.position.z);
    ImGui::SliderFloat("Snow", &app.snowAmount, 0.0f, 1.0f);
    ImGui::SliderFloat("Speed", &app.camera.speed, 1.0f, 20.0f);
    ImGui::SliderFloat("Sun angle", &app.sunAngle, 0.0f, 360.0f);
    ImGui::SliderFloat("Ambient", &app.ambient, 0.0f, 1.0f);
    ImGui::ColorEdit3("Sun color", &app.sunColor.x);
    ImGui::Checkbox("Wireframe", &app.wireframe);
    ImGui::End();
    DebugUI::End();

    CheckGLError("Render");
}

void Application::Update(Application &app, float dt)
{
    Camera::Move(app.camera, dt);
}
