#pragma once

#include <glad/gl.h>

struct Texture
{
    GLuint id = 0;
    int width = 0;
    int height = 0;

    static bool Create(Texture& texture, const char* path);
    static void Bind(Texture& texture, GLuint slot);
    static void Destroy(Texture& texture);

};