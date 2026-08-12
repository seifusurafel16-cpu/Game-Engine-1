#include "Time.h"

Time::Time() {
    lastFrameTime_ = std::chrono::steady_clock::now();
}

Time::~Time() = default;

void Time::reset() {
    lastFrameTime_ = std::chrono::steady_clock::now();
    deltaTime_ = 0.0f;
    elapsedTime_ = 0.0f;
}

void Time::update() {
    const auto now = std::chrono::steady_clock::now();
    const auto duration = std::chrono::duration<float>(now - lastFrameTime_);
    deltaTime_ = duration.count();
    deltaTime_ = deltaTime_ > 0.1f ? 0.1f : deltaTime_;
    elapsedTime_ += deltaTime_;
    lastFrameTime_ = now;
}

float Time::deltaTime() const {
    return deltaTime_;
}

float Time::elapsedTime() const {
    return elapsedTime_;
}
