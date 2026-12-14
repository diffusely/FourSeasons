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

    if (!Texture::Create(app.sand, "assets/textures/sand.png")) {
        Application::Shutdown(app);
        return false;
    }

    if (!Texture::Create(app.rock, "assets/textures/rock.png")) {
        Application::Shutdown(app);
        return false;
    }

    Terrain::Create(app.terrain);
    UBO::Create(app.frameUBO, sizeof(FrameData), 0);
    Shader::BindBlock(app.shader, "Frame", 0);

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
    Texture::Destroy(app.sand); 
    Texture::Destroy(app.rock);
    
    Terrain::Destroy(app.terrain);
    UBO::Destroy(app.frameUBO);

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
    Texture::Bind(app.sand, 2);
    Texture::Bind(app.rock, 3);

    Shader::SetInt(app.shader, "uSand", 2);
    Shader::SetInt(app.shader, "uRock", 3);
    Shader::SetInt(app.shader, "uTexture", 0);
    Shader::SetInt(app.shader, "uSnow", 1);
    Shader::SetFloat(app.shader, "uSnowAmount", app.snowAmount);

    float aspect = (float)app.window.width / (float)app.window.height;

    glm::mat4 view = Camera::GetView(app.camera);
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 500.0f);

    float angle = glm::radians(app.sunAngle);
    glm::vec3 sunDir = glm::normalize(glm::vec3(std::cos(angle), std::sin(angle), 0.3f));

    FrameData frame;
    frame.view = view;
    frame.projection = projection;
    frame.cameraPos = glm::vec4(app.camera.position, 1.0f);
    frame.sunDir = glm::vec4(sunDir, 0.0f);
    frame.sunColor = glm::vec4(app.sunColor, app.ambient);
    UBO::Update(app.frameUBO, &frame, sizeof(FrameData));

    Shader::SetMat4(app.shader, "uModel", glm::mat4(1.0f));
    Terrain::Draw(app.terrain);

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
