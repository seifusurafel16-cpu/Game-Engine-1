#include "Transform.h"

Transform::Transform() = default;
Transform::~Transform() = default;

void Transform::setPosition(const Vec3& position) { position_ = position; }
const Vec3& Transform::position() const { return position_; }
void Transform::setRotation(float rotation) { rotation_ = rotation; }
float Transform::rotation() const { return rotation_; }
void Transform::setScale(const Vec3& scale) { scale_ = scale; }
const Vec3& Transform::scale() const { return scale_; }
