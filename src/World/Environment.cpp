#include "Environment.h"
#include <cmath>

// Convert a color picked by eye to linear light
static glm::vec3 ToLinear(const glm::vec3 &color)
{
    return glm::pow(color, glm::vec3(2.2f));
}

void Environment::Update(Environment &env, const WorldClock &clock)
{
    float angle = glm::radians((clock.timeOfDay - 6.0f) * 15.0f);
    env.sunDir = glm::normalize(glm::vec3(std::cos(angle), std::sin(angle), 0.3f));

    float height = env.sunDir.y;
    float day = glm::smoothstep(-0.1f, 0.25f, height);
    float sunset = 1.0f - glm::smoothstep(0.0f, 0.3f, std::abs(height));

    glm::vec3 orange(1.0f, 0.5f, 0.2f);
    glm::vec3 white(1.0f, 0.95f, 0.85f);
    env.sunColor = glm::mix(orange, white, glm::smoothstep(0.0f, 0.4f, height));
    env.sunColor *= glm::smoothstep(-0.05f, 0.1f, height);

    glm::vec3 moonLight(0.15f, 0.2f, 0.35f);
    env.moonColor = moonLight * glm::smoothstep(-0.05f, 0.1f, -height);
    env.fogDensity = env.fogBase + sunset * 0.006f;

    glm::vec3 nightZenith(0.01f, 0.01f, 0.04f);
    glm::vec3 dayZenith(0.2f, 0.45f, 0.85f);
    glm::vec3 nightHorizon(0.05f, 0.07f, 0.15f);
    glm::vec3 dayHorizon(0.75f, 0.85f, 0.95f);
    glm::vec3 sunsetHorizon(1.0f, 0.5f, 0.25f);

    // Sky colors for this time of day
    env.zenithColor = glm::mix(nightZenith, dayZenith, day);
    env.horizonColor = glm::mix(nightHorizon, dayHorizon, day);
    env.horizonColor = glm::mix(env.horizonColor, sunsetHorizon, sunset * 0.8f);

    env.ambient = glm::mix(0.01f, 0.15f, day);

    // Every color picked by eye goes to linear light
    env.sunColor = ToLinear(env.sunColor);
    env.moonColor = ToLinear(env.moonColor);
    env.zenithColor = ToLinear(env.zenithColor);
    env.horizonColor = ToLinear(env.horizonColor);

}
