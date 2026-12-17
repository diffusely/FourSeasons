#include "Sky.h"

bool Sky::Create(Sky &sky)
{
    if (!Shader::CreateFromFiles(sky.shader, "shaders/sky.vert", "shaders/sky.frag"))
        return false;
    Shader::BindBlock(sky.shader, "Frame", 0);
    VAO::Create(sky.vao);
    return true;
}

void Sky::Draw(Sky &sky)
{
    glDisable(GL_DEPTH_TEST);
    Shader::Bind(sky.shader);
    VAO::Bind(sky.vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glEnable(GL_DEPTH_TEST);
}

void Sky::Destroy(Sky &sky)
{
    Shader::Destroy(sky.shader);
    VAO::Destroy(sky.vao);
}
