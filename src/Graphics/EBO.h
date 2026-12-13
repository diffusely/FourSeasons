#pragma once

#include <glad/gl.h>

struct EBO
{
    GLuint id = 0;
    GLsizei count = 0;

    static void Create(EBO& ebo, const GLuint* indices, GLsizei count);
    static void Bind(EBO& ebo);
    static void Destroy(EBO& ebo);
    
};