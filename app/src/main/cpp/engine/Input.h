#pragma once

#include <cstdint>

enum class InputType : int32_t {
    Press = 0,
    Move = 1,
    Release = 2
};

struct InputEvent {
    InputType type = InputType::Press;
    float x = 0.0f;
    float y = 0.0f;
    bool pressed = false;
};

class Input {
public:
    Input();
    ~Input();

    void handleEvent(const InputEvent& event);
    float pointerX() const;
    float pointerY() const;
    bool isPressed() const;

private:
    float pointerX_ = 0.0f;
    float pointerY_ = 0.0f;
    bool pointerPressed_ = false;
};
