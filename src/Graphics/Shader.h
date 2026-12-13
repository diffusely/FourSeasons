#pragma once

#include <glad/gl.h>

struct Shader
{
    GLuint id = 0;

    static bool Create(Shader& shader, const char* vertexSource, const char* fragmentSource);
    static bool CreateFromFiles(Shader& shader, const char* vertexPath, const char* fragmentPath);
    static void Bind(Shader& shader);
    static void Destroy(Shader& shader);

    // Uniforms
    static void SetFloat(Shader& shader, const char* name, float value);
    static void SetInt(Shader& shader, const char* name, int value);
};