#include "Transform.h"
#include <glm/gtx/matrix_decompose.hpp>

namespace GameEngine {

Transform::Transform() 
    : position(0.0f), rotation(1.0f, 0.0f, 0.0f, 0.0f), scale(1.0f), parent(nullptr) {}

void Transform::setPosition(const vec3& pos) {
    position = pos;
    markDirty();
}

void Transform::setRotation(const quat& rot) {
    rotation = glm::normalize(rot);
    markDirty();
}

void Transform::setRotationEuler(const vec3& euler) {
    rotation = Math::eulerToQuaternion(euler);
    markDirty();
}

void Transform::setScale(const vec3& scl) {
    scale = scl;
    markDirty();
}

vec3 Transform::getRotationEuler() const {
    return Math::quaternionToEuler(rotation);
}

vec3 Transform::getWorldPosition() const {
    if (!parent) return position;
    mat4 parentWorld = parent->getWorldMatrix();
    return vec3(parentWorld * vec4(position, 1.0f));
}

quat Transform::getWorldRotation() const {
    if (!parent) return rotation;
    return parent->getWorldRotation() * rotation;
}

vec3 Transform::getWorldScale() const {
    if (!parent) return scale;
    return parent->getWorldScale() * scale;
}

mat4 Transform::getLocalMatrix() const {
    return Math::createTransformMatrix(position, rotation, scale);
}

mat4 Transform::getWorldMatrix() const {
    if (worldMatrixDirty) {
        if (!parent) {
            cachedWorldMatrix = getLocalMatrix();
        } else {
            cachedWorldMatrix = parent->getWorldMatrix() * getLocalMatrix();
        }
        worldMatrixDirty = false;
    }
    return cachedWorldMatrix;
}

void Transform::translate(const vec3& offset) {
    position += offset;
    markDirty();
}

void Transform::rotate(const vec3& axis, float angle) {
    quat delta = glm::angleAxis(angle, glm::normalize(axis));
    rotation = rotation * delta;
    rotation = glm::normalize(rotation);
    markDirty();
}

void Transform::rotateEuler(const vec3& euler) {
    rotation = rotation * Math::eulerToQuaternion(euler);
    rotation = glm::normalize(rotation);
    markDirty();
}

vec3 Transform::getForward() const {
    return glm::rotate(rotation, vec3(0.0f, 0.0f, -1.0f));
}

vec3 Transform::getRight() const {
    return glm::rotate(rotation, vec3(1.0f, 0.0f, 0.0f));
}

vec3 Transform::getUp() const {
    return glm::rotate(rotation, vec3(0.0f, 1.0f, 0.0f));
}

void Transform::setParent(Transform* parent_) {
    parent = parent_;
    markDirty();
}

void Transform::markDirty() {
    worldMatrixDirty = true;
}

}
