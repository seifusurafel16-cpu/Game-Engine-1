#include "GameObject.h"

GameObject::GameObject(const Vec3& position)
    : position_(position), scale_(Vec3(1.0f, 1.0f, 1.0f)) {
}

GameObject::~GameObject() = default;

void GameObject::setPosition(const Vec3& position) {
    position_ = position;
}

const Vec3& GameObject::position() const {
    return position_;
}

void GameObject::setScale(const Vec3& scale) {
    scale_ = scale;
}

const Vec3& GameObject::scale() const {
    return scale_;
}

void GameObject::update(float) {
}

void GameObject::render() {
}
