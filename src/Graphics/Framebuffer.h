#pragma once
#include <glad/gl.h>

struct Framebuffer
{
    GLuint id = 0;
    GLuint color = 0;   // texture with the picture
    GLuint depth = 0;   // depth buffer, we never read it
    int width = 0;
    int height = 0;

    static bool Create(Framebuffer& fb, int width, int height);
    static void Bind(Framebuffer& fb);
    static void Unbind();
    static void Destroy(Framebuffer& fb);
};