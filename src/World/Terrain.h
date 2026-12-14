#pragma once
#include "Graphics/Mesh.h"

struct Terrain
{
    Mesh mesh;

    static void Create(Terrain& terrain);
    static void Draw(Terrain& terrain);
    static void Destroy(Terrain& terrain);
    static float GetHeight(float x, float z);
};