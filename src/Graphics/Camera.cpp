#include "Camera.h"
#include <SDL3/SDL.h>
#include <glm/ext/matrix_transform.hpp>

glm::mat4 Camera::GetView(const Camera &camera)
{
    return glm::lookAt(camera.position, camera.position + camera.front, camera.up);
}

void Camera::Move(Camera &camera, float dt)
{
    const bool* keys = SDL_GetKeyboardState(nullptr);
    glm::vec3 right = glm::normalize(glm::cross(camera.front, camera.up));

    if (keys[SDL_SCANCODE_W]) {
        camera.position += camera.front * camera.speed * dt;
    }
    if (keys[SDL_SCANCODE_A]) {
        camera.position -= right * camera.speed * dt;
    }
    if (keys[SDL_SCANCODE_S]) {
        camera.position -= camera.front * camera.speed * dt;
    }
    if (keys[SDL_SCANCODE_D]) {
        camera.position += right * camera.speed * dt;
    }
}
