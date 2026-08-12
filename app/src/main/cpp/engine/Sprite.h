#pragma once

#include "GameObject.h"

class Sprite : public GameObject {
public:
    Sprite();
    explicit Sprite(const Vec3& position);
    ~Sprite() override;

    void setSize(float width, float height);
    const Vec2& size() const;
    void setColor(float r, float g, float b, float a);
    const Vec4& color() const;

    void update(float deltaTime) override;
    void render() override;

private:
    Vec2 size_ = Vec2(1.0f, 1.0f);
    Vec4 color_ = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
};
