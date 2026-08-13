#pragma once

#include "Math.h"
#include <vector>
#include <map>

namespace GameEngine {

enum class InputType {
    TouchDown,
    TouchMove,
    TouchUp,
    Gyroscope,
    Accelerometer
};

struct TouchInput {
    int pointerId = 0;
    float x = 0.0f;
    float y = 0.0f;
    InputType type = InputType::TouchMove;
};

struct MotionInput {
    vec3 acceleration = vec3(0.0f);
    vec3 rotation = vec3(0.0f);
};

class InputManager {
public:
    InputManager();
    ~InputManager() = default;

    static InputManager& getInstance();

    void onTouchDown(int pointerId, float x, float y);
    void onTouchMove(int pointerId, float x, float y);
    void onTouchUp(int pointerId, float x, float y);
    void onMotion(const vec3& accel, const vec3& gyro);

    const std::vector<TouchInput>& getTouchInputs() const { return touchInputs; }
    const MotionInput& getMotionInput() const { return motionInput; }

    bool isTouchPressed(int pointerId) const;
    vec2 getTouchPosition(int pointerId) const;

    void clearInputs();

private:
    std::vector<TouchInput> touchInputs;
    MotionInput motionInput;
    std::map<int, vec2> activeTouches;
};

}

