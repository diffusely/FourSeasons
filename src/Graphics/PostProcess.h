#pragma once
#include "Graphics/Shader.h"
#include "Graphics/VAO.h"
#include "Graphics/Framebuffer.h"

struct PostProcess
{
    Shader shader;
    VAO vao;

    static bool Create(PostProcess &post);
    static void Draw(PostProcess &post, Framebuffer &scene, float exposure);
    static void Destroy(PostProcess &post);

};
