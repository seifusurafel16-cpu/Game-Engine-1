#pragma once

#include <chrono>

namespace GameEngine {

class Time {
public:
    Time();
    ~Time() = default;

    void update();
    void reset();

    float getDeltaTime() const { return deltaTime; }
    float getTotalTime() const { return totalTime; }
    float getFrameRate() const { return frameRate; }

private:
    float deltaTime = 0.0f;
    float totalTime = 0.0f;
    float frameRate = 60.0f;
    std::chrono::high_resolution_clock::time_point lastTime;
};

}
