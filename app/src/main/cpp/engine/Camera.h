#pragma once

#include "Math.h"

class Camera {
public:
    Camera();
    ~Camera();

    void resize(int width, int height);
    void setPosition(const Vec2& position);
    void setZoom(float zoom);
    void update();

    const Mat4& viewMatrix() const;
    const Mat4& projectionMatrix() const;

private:
    Vec2 position_ = Vec2(0.0f, 0.0f);
    float zoom_ = 1.0f;
    int width_ = 1;
    int height_ = 1;
    Mat4 view_;
    Mat4 projection_;
};
