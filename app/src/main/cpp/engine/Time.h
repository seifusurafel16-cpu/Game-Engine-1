#pragma once

#include <chrono>

class Time {
public:
    Time();
    ~Time();

    void reset();
    void update();
    float deltaTime() const;
    float elapsedTime() const;

private:
    std::chrono::steady_clock::time_point lastFrameTime_;
    float deltaTime_ = 0.0f;
    float elapsedTime_ = 0.0f;
};
