#pragma once
#include "World/WorldClock.h"
#include <glm/glm.hpp>

struct Environment
{
    glm::vec3 sunDir{0.0f, 1.0f, 0.0f};
    glm::vec3 sunColor{1.0f};
    glm::vec3 moonColor{0.0f};
    glm::vec3 zenithColor{0.0f};
    glm::vec3 horizonColor{0.0f};

    float ambient = 0.2f;
    float fogDensity = 0.004f;
    float fogBase = 0.004f;
    
    static void Update(Environment& env, const WorldClock& clock);
};