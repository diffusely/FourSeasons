#pragma once

#include "Graphics/Shader.h"
#include "Graphics/VAO.h"

struct Sky
{
    Shader shader;
    VAO vao;

    static bool Create(Sky& sky);
    static void Draw(Sky& sky);
    static void Destroy(Sky& sky);
};