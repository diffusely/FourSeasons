#include "Environment.h"
#include <cmath>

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

    glm::vec3 nightSky(0.02f, 0.03f, 0.08f);
    glm::vec3 daySky(0.45f, 0.7f, 0.95f);
    glm::vec3 sunsetSky(0.9f, 0.45f, 0.25f);
    env.skyColor = glm::mix(nightSky, daySky, day);
    env.skyColor = glm::mix(env.skyColor, sunsetSky, sunset * 0.7f);

    env.ambient = glm::mix(0.05f, 0.3f, day);
}