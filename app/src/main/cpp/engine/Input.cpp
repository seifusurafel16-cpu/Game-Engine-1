#include "Input.h"
#include <algorithm>

namespace GameEngine {

static InputManager* g_inputManager = nullptr;

InputManager::InputManager() : motionInput({vec3(0.0f), vec3(0.0f)}) {}

InputManager& InputManager::getInstance() {
    if (!g_inputManager) {
        g_inputManager = new InputManager();
    }
    return *g_inputManager;
}

void InputManager::onTouchDown(int pointerId, float x, float y) {
    TouchInput touch = {pointerId, x, y, InputType::TouchDown};
    touchInputs.push_back(touch);
    activeTouches[pointerId] = vec2(x, y);
}

void InputManager::onTouchMove(int pointerId, float x, float y) {
    TouchInput touch = {pointerId, x, y, InputType::TouchMove};
    touchInputs.push_back(touch);
    if (activeTouches.count(pointerId)) {
        activeTouches[pointerId] = vec2(x, y);
    }
}

void InputManager::onTouchUp(int pointerId, float x, float y) {
    TouchInput touch = {pointerId, x, y, InputType::TouchUp};
    touchInputs.push_back(touch);
    activeTouches.erase(pointerId);
}

void InputManager::onMotion(const vec3& accel, const vec3& gyro) {
    motionInput.acceleration = accel;
    motionInput.rotation = gyro;
}

bool InputManager::isTouchPressed(int pointerId) const {
    return activeTouches.count(pointerId) > 0;
}

vec2 InputManager::getTouchPosition(int pointerId) const {
    auto it = activeTouches.find(pointerId);
    if (it != activeTouches.end()) {
        return it->second;
    }
    return vec2(0.0f);
}

void InputManager::clearInputs() {
    touchInputs.clear();
}

}
