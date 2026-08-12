#include "Application.h"

Application::Application() = default;
Application::~Application() = default;

void Application::initialize() {
    // Runtime initialization hook.
}

void Application::shutdown() {
    // Runtime shutdown hook.
}

void Application::setWindowSize(int width, int height) {
    width_ = width > 0 ? width : 1;
    height_ = height > 0 ? height : 1;
}

int Application::width() const {
    return width_;
}

int Application::height() const {
    return height_;
}

float Application::aspectRatio() const {
    return static_cast<float>(width_) / static_cast<float>(height_);
}
