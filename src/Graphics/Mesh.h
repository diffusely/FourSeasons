#pragma once

#include "Graphics/VAO.h"
#include "Graphics/VBO.h"
#include "Graphics/EBO.h"

#include <vector>

struct Mesh
{
    VAO vao;
    VBO vbo;
    EBO ebo;

    static void Create(Mesh& mesh, 
                       const std::vector<float> &vertices,
                       const std::vector<GLuint> &indices);

    static void Draw(Mesh& mesh);
    static void Destroy(Mesh& mesh);

};