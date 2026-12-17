#pragma once
#include <glm/glm.hpp>

struct FrameData
{
    glm::mat4 view{1.0f};
    glm::mat4 projection{1.0f};
    glm::vec4 cameraPos{0.0f};
    glm::vec4 sunDir{0.0f};
    glm::vec4 sunColor{0.0f}; // w = ambient

    glm::vec4 zenithColor{0.0f};
    glm::vec4 horizonColor{0.0f};

    glm::vec4 moonColor{0.0f};
    glm::vec4 fog{0.0f}; 
};