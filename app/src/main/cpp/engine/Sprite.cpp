#include "Sprite.h"

Sprite::Sprite() : Sprite(Vec3(0.0f, 0.0f, 0.0f)) {}

Sprite::Sprite(const Vec3& position) : GameObject(position) {
    color_ = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
    size_ = Vec2(1.0f, 1.0f);
}

Sprite::~Sprite() = default;

void Sprite::setSize(float width, float height) {
    size_ = Vec2(width, height);
}

const Vec2& Sprite::size() const {
    return size_;
}

void Sprite::setColor(float r, float g, float b, float a) {
    color_ = Vec4(r, g, b, a);
}

const Vec4& Sprite::color() const {
    return color_;
}

void Sprite::update(float deltaTime) {
    (void)deltaTime;
}

void Sprite::render() {
}
