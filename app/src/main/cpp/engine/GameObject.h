#pragma once

#include "Math.h"

class GameObject {
public:
    explicit GameObject(const Vec3& position = Vec3(0.0f, 0.0f, 0.0f));
    virtual ~GameObject();

    void setPosition(const Vec3& position);
    const Vec3& position() const;
    void setScale(const Vec3& scale);
    const Vec3& scale() const;

    virtual void update(float deltaTime);
    virtual void render();

protected:
    Vec3 position_;
    Vec3 scale_;
};
