#pragma once

#include "Math.h"

class Transform {
public:
    Transform();
    ~Transform();

    void setPosition(const Vec3& position);
    const Vec3& position() const;
    void setRotation(float rotation);
    float rotation() const;
    void setScale(const Vec3& scale);
    const Vec3& scale() const;

private:
    Vec3 position_ = Vec3(0.0f, 0.0f, 0.0f);
    Vec3 scale_ = Vec3(1.0f, 1.0f, 1.0f);
    float rotation_ = 0.0f;
};
