#pragma once
#include <glad/gl.h>

struct UBO
{
    GLuint id = 0;

    static void Create(UBO& ubo, GLsizeiptr size, GLuint slot);
    static void Update(UBO& ubo, const void* data, GLsizeiptr size);
    static void Destroy(UBO& ubo);
};
