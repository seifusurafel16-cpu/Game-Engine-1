#include "Camera.h"

Camera::Camera() = default;
Camera::~Camera() = default;

void Camera::resize(int width, int height) {
    width_ = width > 0 ? width : 1;
    height_ = height > 0 ? height : 1;
    projection_ = Mat4();
    projection_.m[0] = 2.0f / static_cast<float>(width_);
    projection_.m[5] = 2.0f / static_cast<float>(height_);
    projection_.m[10] = 1.0f;
    projection_.m[15] = 1.0f;
}

void Camera::setPosition(const Vec2& position) {
    position_ = position;
}

void Camera::setZoom(float zoom) {
    zoom_ = zoom > 0.0f ? zoom : 0.01f;
}

void Camera::update() {
    view_ = Mat4();
    view_.m[0] = 1.0f / zoom_;
    view_.m[5] = 1.0f / zoom_;
    view_.m[12] = -position_.x / zoom_;
    view_.m[13] = -position_.y / zoom_;
    view_.m[15] = 1.0f;
}

const Mat4& Camera::viewMatrix() const { return view_; }
const Mat4& Camera::projectionMatrix() const { return projection_; }
