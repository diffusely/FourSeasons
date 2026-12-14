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

    // Cube: 6 faces, 4 vertices each. Position, color, UV
    std::vector<float> vertices{
        // Front
        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 0.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 0.0f,
        -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  0.0f, 1.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,  1.0f, 1.0f,

        // Back
         0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 0.0f,
         0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  0.0f, 1.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,  1.0f, 1.0f,

        // Left
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f,  0.0f, 1.0f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  1.0f, 1.0f,

        // Right
         0.5f, -0.5f,  0.5f,  1.0f, 1.0f, 0.0f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,  1.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f,  1.0f, 1.0f,

        // Top
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 1.0f,  0.0f, 0.0f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 1.0f,  1.0f, 0.0f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f,  0.0f, 1.0f,
         0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f,  1.0f, 1.0f,

        // Bottom
        -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 0.0f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f,  1.0f, 0.0f,
        -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f,  0.0f, 1.0f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f,  1.0f, 1.0f
    };

    std::vector<GLuint> indices{
         0,  1,  3,   0,  3,  2,  // Front
         4,  5,  7,   4,  7,  6,  // Back
         8,  9, 11,   8, 11, 10,  // Left
        12, 13, 15,  12, 15, 14,  // Right
        16, 17, 19,  16, 19, 18,  // Top
        20, 21, 23,  20, 23, 22   // Bottom
    };

    VAO::Create(app.vao);
    VAO::Bind(app.vao);
    VBO::Create(app.vbo, vertices.data(), vertices.size() * sizeof(float));
    EBO::Create(app.ebo, indices.data(), (GLsizei)indices.size());

    VAO::SetLayout<glm::vec3, glm::vec3, glm::vec2>();

    CheckGLError("Init");
    app.running = true;

    // SDl
    SDL_SetWindowRelativeMouseMode(app.window.handle, true);

    // GL
    glEnable(GL_DEPTH_TEST);

    // Time
    app.lastTime = SDL_GetTicksNS();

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
    Shader::Destroy(app.shader);
    Texture::Destroy(app.texture);
    Texture::Destroy(app.snow);
    EBO::Destroy(app.ebo);
    VBO::Destroy(app.vbo);
    VAO::Destroy(app.vao);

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

        if (event.type == SDL_EVENT_MOUSE_MOTION)
            Camera::Look(app.camera, event.motion.xrel, event.motion.yrel);

        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE)
            app.running = false;
    }
}

void Application::Render(Application &app)
{
    if (app.window.height == 0)
        return;

    glClearColor(0.1f, 0.2f, 0.4f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    Shader::Bind(app.shader);
    Texture::Bind(app.texture, 0);
    Texture::Bind(app.snow, 1);
    VAO::Bind(app.vao);

    Shader::SetInt(app.shader, "uTexture", 0);
    float time = SDL_GetTicks() / 1000.0f;

    Shader::SetInt(app.shader, "uSnow", 1);
    Shader::SetFloat(app.shader, "uSnowAmount", std::sin(time) * 0.5f + 0.5f);

    float aspect = (float)app.window.width / (float)app.window.height;

    glm::mat4 model = glm::rotate(glm::mat4(1.0f), time, glm::normalize(glm::vec3(0.5f, 1.0f, 0.0f)));
    glm::mat4 view = Camera::GetView(app.camera);
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);

    Shader::SetMat4(app.shader, "uModel", model);
    Shader::SetMat4(app.shader, "uView", view);
    Shader::SetMat4(app.shader, "uProjection", projection);

    glDrawElements(GL_TRIANGLES, app.ebo.count, GL_UNSIGNED_INT, nullptr);
    CheckGLError("Render");
}

void Application::Update(Application &app, float dt)
{
    Camera::Move(app.camera, dt);
}
