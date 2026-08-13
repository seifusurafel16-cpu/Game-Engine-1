#pragma once

#include "Math.h"
#include <memory>

namespace GameEngine {

class Transform {
public:
    Transform();
    ~Transform() = default;

    void setPosition(const vec3& pos);
    void setRotation(const quat& rot);
    void setRotationEuler(const vec3& euler);
    void setScale(const vec3& scl);

    vec3 getPosition() const { return position; }
    quat getRotation() const { return rotation; }
    vec3 getRotationEuler() const;
    vec3 getScale() const { return scale; }

    vec3 getWorldPosition() const;
    quat getWorldRotation() const;
    vec3 getWorldScale() const;

    mat4 getLocalMatrix() const;
    mat4 getWorldMatrix() const;

    void translate(const vec3& offset);
    void rotate(const vec3& axis, float angle);
    void rotateEuler(const vec3& euler);

    vec3 getForward() const;
    vec3 getRight() const;
    vec3 getUp() const;

    void setParent(Transform* parent);
    Transform* getParent() const { return parent; }

private:
    vec3 position = vec3(0.0f);
    quat rotation = quat(1.0f, 0.0f, 0.0f, 0.0f);
    vec3 scale = vec3(1.0f);

    Transform* parent = nullptr;
    mutable mat4 cachedWorldMatrix;
    mutable bool worldMatrixDirty = true;

    void markDirty();
};

}

