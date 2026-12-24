#include "Water.h"
#include "WorldConfig.h"
#include <vector>

static const int POINTS = 200;

bool Water::Create(Water &water)
{
     if (!Shader::CreateFromFiles(water.shader, "shaders/water.vert", "shaders/water.frag"))
        return false;
    Shader::BindBlock(water.shader, "Frame", 0);

    std::vector<float> vertices;
    std::vector<GLuint> indices;
    float step = WORLD_SIZE / (POINTS - 1);

    for (int iz = 0; iz < POINTS; iz++) {
        for (int ix = 0; ix < POINTS; ix++) {
            float x = -WORLD_SIZE * 0.5f + ix * step;
            float z = -WORLD_SIZE * 0.5f + iz * step;

            vertices.insert(vertices.end(), {
                x, 0.0f, z,
                0.0f, 1.0f, 0.0f,
                Terrain::GetHeight(x, z), 0.0f
            });
        }
    }

    for (int iz = 0; iz < POINTS - 1; iz++) {
        for (int ix = 0; ix < POINTS - 1; ix++) {
            GLuint a = iz * POINTS + ix;
            GLuint b = a + 1;
            GLuint c = a + POINTS;
            GLuint d = c + 1;

            indices.insert(indices.end(), { a, c, b,  b, c, d });
        }
    }

    Mesh::Create(water.mesh, vertices, indices);
    return true;
}

void Water::Draw(Water &water, float time)
{
    Shader::Bind(water.shader);
    Shader::SetFloat(water.shader, "uTime", time);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    Mesh::Draw(water.mesh);
    glDisable(GL_BLEND);
}

void Water::Destroy(Water &water)
{
    Shader::Destroy(water.shader);
    Mesh::Destroy(water.mesh);
}
