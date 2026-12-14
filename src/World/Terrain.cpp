#include "Terrain.h"
#include <glm/glm.hpp>
#include <glm/gtc/noise.hpp>

static const int POINTS = 256;
static const float SIZE = 100.0f;
static const float MAX_HEIGHT = 20.0f;

void Terrain::Create(Terrain &terrain)
{
    std::vector<float> vertices;
    std::vector<GLuint> indices;
    float step = SIZE / (POINTS - 1);

    for (int iz = 0; iz < POINTS; iz++) {
        for (int ix = 0; ix < POINTS; ix++) {
            float x = -SIZE * 0.5f + ix * step;
            float z = -SIZE * 0.5f + iz * step;
            float y = GetHeight(x, z);

            glm::vec3 normal = glm::normalize(glm::vec3(
                GetHeight(x - step, z) - GetHeight(x + step, z),
                2.0f * step,
                GetHeight(x, z - step) - GetHeight(x, z + step)));

            vertices.insert(vertices.end(), {
                x, y, z,
                normal.x, normal.y, normal.z,
                x * 0.2f, z * 0.2f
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

    Mesh::Create(terrain.mesh, vertices, indices);
}

void Terrain::Draw(Terrain &terrain)
{
    Mesh::Draw(terrain.mesh);
}

void Terrain::Destroy(Terrain &terrain)
{
    Mesh::Destroy(terrain.mesh);
}

float Terrain::GetHeight(float x, float z)
{
    float height = 0.0f;
    float amplitude = 1.0f;
    float frequency = 0.03f;
    float total = 0.0f;

    for (int i = 0; i < 5; i++) {
        height += glm::perlin(glm::vec2(x, z) * frequency) * amplitude;
        total += amplitude;
        amplitude *= 0.5f;
        frequency *= 2.0f;
    }
    height = height / total * 0.5f + 0.5f;

    float distance = glm::length(glm::vec2(x, z)) / (SIZE * 0.5f);
    float mask = 1.0f - glm::smoothstep(0.3f, 1.0f, distance);

    return (height * mask - 0.15f) * MAX_HEIGHT;
}
