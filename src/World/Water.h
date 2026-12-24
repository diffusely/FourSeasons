#pragma once
#include "Graphics/Mesh.h"
#include "Graphics/Shader.h"
#include "World/Terrain.h"

struct Water
{
    Mesh mesh;
    Shader shader;

    static bool Create(Water& water);
    static void Draw(Water& water, float time);
    static void Destroy(Water& water);
};