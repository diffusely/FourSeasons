#include "Terrain.h"
#include "WorldConfig.h"

#include <algorithm>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/noise.hpp>

static const int POINTS = 400;
static const float MAX_HEIGHT = 20.0f;

void Terrain::Create(Terrain &terrain)
{
    std::vector<float> vertices;
    std::vector<GLuint> indices;
    float step = WORLD_SIZE / (POINTS - 1);

    // 1. Compute every height once
    std::vector<float> heights(POINTS * POINTS);
    for (int iz = 0; iz < POINTS; iz++) {
        for (int ix = 0; ix < POINTS; ix++) {
            float x = -WORLD_SIZE * 0.5f + ix * step;
            float z = -WORLD_SIZE * 0.5f + iz * step;
            heights[iz * POINTS + ix] = GetHeight(x, z);
        }
    }

    // 2. Build vertices, normals come from the stored heights
    for (int iz = 0; iz < POINTS; iz++) {
        for (int ix = 0; ix < POINTS; ix++) {
            float x = -WORLD_SIZE * 0.5f + ix * step;
            float z = -WORLD_SIZE * 0.5f + iz * step;
            float y = heights[iz * POINTS + ix];

            // Neighbours, clamped so we never leave the grid
            int left  = std::max(ix - 1, 0);
            int right = std::min(ix + 1, POINTS - 1);
            int back  = std::max(iz - 1, 0);
            int front = std::min(iz + 1, POINTS - 1);

            glm::vec3 normal = glm::normalize(glm::vec3(
                heights[iz * POINTS + left] - heights[iz * POINTS + right],
                2.0f * step,
                heights[back * POINTS + ix] - heights[front * POINTS + ix]));

            vertices.insert(vertices.end(), {
                x, y, z,
                normal.x, normal.y, normal.z,
                x * 0.2f, z * 0.2f
            });
        }
    }

    // 3. Two triangles per grid cell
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
    // Noise: 5 layers, big hills plus small details
    float noise = 0.0f;
    float amplitude = 1.0f;
    float frequency = 0.03f;
    float total = 0.0f;

    for (int i = 0; i < 5; i++) {
        noise += glm::perlin(glm::vec2(x, z) * frequency) * amplitude;
        total += amplitude;
        amplitude *= 0.5f;
        frequency *= 2.0f;
    }
    noise = noise / total * 0.5f + 0.5f;   // now 0..1

    // Island mask: 1 in the centre, 0 at the coast
    float distance = glm::length(glm::vec2(x, z)) / ISLAND_RADIUS;
    float mask = 1.0f - glm::smoothstep(0.3f, 1.0f, distance);

    float height = (noise * mask - 0.15f) * MAX_HEIGHT;

    // Seabed: gets deeper away from the island
    height -= glm::smoothstep(0.8f, 3.0f, distance) * 25.0f;
    return height;
}
