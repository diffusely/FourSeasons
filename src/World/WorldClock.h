#pragma once

struct WorldClock
{
    float timeOfDay = 10.0f;
    float speed = 0.5f;

    static void Update(WorldClock& clock, float dt);
};