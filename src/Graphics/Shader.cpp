#include "Shader.h"
#include <SDL3/SDL.h>
#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <sstream>
#include <string>

static bool ReadFile(const std::string &path, std::string &text)
{
    std::ifstream file(path);
    if (!file.is_open()) {
        SDL_Log("Failed to open shader file: %s", path.c_str());
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        // Not an include: keep the line as it is
        if (line.rfind("#include", 0) != 0) {
            text += line + "\n";
            continue;
        }

        // #include "name": paste that file here
        size_t first = line.find('"');
        size_t last = line.rfind('"');
        if (first == std::string::npos || first == last) {
            SDL_Log("Bad #include in shader file: %s", path.c_str());
            return false;
        }

        std::string name = line.substr(first + 1, last - first - 1);
        if (!ReadFile("shaders/" + name, text))
            return false;
    }
    return true;
}

static GLuint CompileShader(GLenum type, const char *source)
{
    GLuint id = glCreateShader(type);
    glShaderSource(id, 1, &source, nullptr);
    glCompileShader(id);

    GLint ok = 0;
    glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetShaderInfoLog(id, sizeof(log), nullptr, log);

        if (type == GL_VERTEX_SHADER)
            SDL_Log("Vertex shader compilation failed: %s", log);
        else
            SDL_Log("Fragment shader compilation failed: %s", log);

        glDeleteShader(id);
        return 0;
    }

    return id;
}

bool Shader::Create(Shader &shader, const char *vertexSource, const char *fragmentSource)
{
    GLuint vertex = CompileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragment = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (vertex == 0 || fragment == 0) {
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        return false;
    }

    shader.id = glCreateProgram();
    glAttachShader(shader.id, vertex);
    glAttachShader(shader.id, fragment);
    glLinkProgram(shader.id);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint ok = 0;
    glGetProgramiv(shader.id, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[512];
        glGetProgramInfoLog(shader.id, sizeof(log), nullptr, log);
        SDL_Log("Shader program linking failed: %s", log);

        Destroy(shader);
        return false;
    }

    return true;
}

bool Shader::CreateFromFiles(Shader &shader, const std::string &vertexPath, const std::string &fragmentPath)
{
    std::string vertexSource;
    std::string fragmentSource;

    if (!ReadFile(vertexPath, vertexSource))
        return false;

    if (!ReadFile(fragmentPath, fragmentSource))
        return false;

    return Create(shader, vertexSource.c_str(), fragmentSource.c_str());
}

void Shader::Bind(Shader &shader)
{
    glUseProgram(shader.id);
}

void Shader::Destroy(Shader &shader)
{
    if (shader.id != 0)
        glDeleteProgram(shader.id);
    shader.id = 0;
}

void Shader::BindBlock(Shader &shader, const char *name, GLuint slot)
{
    GLuint index = glGetUniformBlockIndex(shader.id, name);
    if (index == GL_INVALID_INDEX) {
        SDL_Log("Uniform block not found: %s", name);
        return;
    }
    glUniformBlockBinding(shader.id, index, slot);
}

void Shader::SetFloat(Shader &shader, const char *name, float value)
{
    GLint location = glGetUniformLocation(shader.id, name);
    glUniform1f(location, value);
}

void Shader::SetInt(Shader &shader, const char *name, int value)
{
    GLint location = glGetUniformLocation(shader.id, name);
    glUniform1i(location, value);
}

void Shader::SetMat4(Shader &shader, const char *name, const glm::mat4 &value)
{
    GLint location = glGetUniformLocation(shader.id, name);
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::SetVec3(Shader &shader, const char* name, const glm::vec3& value)
{
    GLint location = glGetUniformLocation(shader.id, name);
    glUniform3fv(location, 1, glm::value_ptr(value));
}
