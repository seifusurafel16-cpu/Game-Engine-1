#include "Input.h"

Input::Input() = default;
Input::~Input() = default;

void Input::handleEvent(const InputEvent& event) {
    pointerX_ = event.x;
    pointerY_ = event.y;
    pointerPressed_ = event.pressed;
}

float Input::pointerX() const {
    return pointerX_;
}

float Input::pointerY() const {
    return pointerY_;
}

bool Input::isPressed() const {
    return pointerPressed_;
}
