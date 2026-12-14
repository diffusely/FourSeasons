#pragma once

#include <glm/glm.hpp>

struct Camera
{
    glm::vec3 position{0, 20, 60};
    glm::vec3 front{0, 0, -1};
    glm::vec3 up{0, 1, 0};

    float yaw = -90;
    float pitch = 0;
    float speed = 15;

    float sensitivity = 0.1f;

    static glm::mat4 GetView(const Camera& camera);
    static void Move(Camera& camera, float dt);
    static void Look(Camera& camera, float dx, float dy);
};