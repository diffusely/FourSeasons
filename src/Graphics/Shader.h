#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <string>

struct Shader
{
    GLuint id = 0;

    static bool Create(Shader& shader, const char* vertexSource, const char* fragmentSource);
    static bool CreateFromFiles(Shader& shader, const std::string& vertexPath, const std::string& fragmentPath);
    static void Bind(Shader& shader);
    static void Destroy(Shader& shader);

    // Bind uniforms
    static void BindBlock(Shader& shader, const char* name, GLuint slot);

    // Uniforms
    static void SetFloat(Shader& shader, const char* name, float value);
    static void SetInt(Shader& shader, const char* name, int value);
    static void SetMat4(Shader& shader, const char* name, const glm::mat4& value);
    static void SetVec3(Shader& shader, const char* name, const glm::vec3& value);
};