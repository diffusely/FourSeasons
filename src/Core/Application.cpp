#include "Application.h"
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
        -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
        0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f
    };

    std::vector<GLuint> indices{
        0, 1, 3,
        0, 3, 2
    };

    VAO::Create(app.vao);
    VAO::Bind(app.vao);
    VBO::Create(app.vbo, vertices.data(), vertices.size() * sizeof(float));
    EBO::Create(app.ebo, indices.data(), (GLsizei)indices.size());

    VAO::SetLayout<glm::vec3, glm::vec3, glm::vec2>();

    CheckGLError("Init");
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
    Shader::Destroy(app.shader);
    Texture::Destroy(app.texture);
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
    }
}

void Application::Render(Application &app)
{
    glClearColor(0.1f, 0.2f, 0.4f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    Shader::Bind(app.shader);
    Texture::Bind(app.texture, 0);
    Texture::Bind(app.snow, 1);
    VAO::Bind(app.vao);

    Shader::SetInt(app.shader, "uTexture", 0);
    float time = SDL_GetTicks() / 1000.0f;

    Texture::Bind(app.snow, 1);
    Shader::SetInt(app.shader, "uSnow", 1);
    Shader::SetFloat(app.shader, "uSnowAmount", std::sin(time) * 0.5f + 0.5f);

    glDrawElements(GL_TRIANGLES, app.ebo.count, GL_UNSIGNED_INT, nullptr);
    CheckGLError("Render");
}
