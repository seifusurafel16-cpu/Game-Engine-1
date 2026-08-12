#include "Time.h"

namespace GameEngine {

Time::Time() {
    lastTime = std::chrono::high_resolution_clock::now();
}

void Time::update() {
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastTime);
    deltaTime = duration.count() / 1000.0f;
    totalTime += deltaTime;
    lastTime = currentTime;
    frameRate = deltaTime > 0 ? 1.0f / deltaTime : 60.0f;
}

void Time::reset() {
    deltaTime = 0.0f;
    totalTime = 0.0f;
    lastTime = std::chrono::high_resolution_clock::now();
}

}
