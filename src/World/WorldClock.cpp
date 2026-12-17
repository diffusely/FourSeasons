#include "WorldClock.h"
#include <cmath>

void WorldClock::Update(WorldClock &clock, float dt)
{
    clock.timeOfDay += clock.speed * dt;
    clock.timeOfDay = std::fmod(clock.timeOfDay, 24.0f);
}
