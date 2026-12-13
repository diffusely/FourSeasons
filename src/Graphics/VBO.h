#pragma once

#include <glad/gl.h>

struct VBO
{
    GLuint id = 0;

    static void Create(VBO& vbo, const void* data, GLsizeiptr size);
    static void Bind(VBO& vbo);
    static void Destroy(VBO& vbo);
};
