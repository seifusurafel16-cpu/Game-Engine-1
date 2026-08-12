#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <cmath>

namespace GameEngine {

using vec2 = glm::vec2;
using vec3 = glm::vec3;
using vec4 = glm::vec4;
using mat3 = glm::mat3;
using mat4 = glm::mat4;
using quat = glm::quat;

class Math {
public:
    static constexpr float PI = 3.14159265359f;
    static constexpr float DEG2RAD = PI / 180.0f;
    static constexpr float RAD2DEG = 180.0f / PI;

    static float toRadians(float degrees) {
        return degrees * DEG2RAD;
    }

    static float toDegrees(float radians) {
        return radians * RAD2DEG;
    }

    static vec3 quaternionToEuler(const quat& q) {
        vec3 euler;
        auto xx = q.x * q.x;
        auto yy = q.y * q.y;
        auto zz = q.z * q.z;
        auto xy = q.x * q.y;
        auto zw = q.z * q.w;
        auto zx = q.z * q.x;
        auto yw = q.y * q.w;
        auto yz = q.y * q.z;
        auto xw = q.x * q.w;

        euler.x = std::atan2(2.0f * (yw + zx), 1.0f - 2.0f * (xx + zz));
        euler.y = std::asin(2.0f * (zw - xy));
        euler.z = std::atan2(2.0f * (xw + yz), 1.0f - 2.0f * (yy + zz));
        return euler;
    }

    static quat eulerToQuaternion(const vec3& euler) {
        float cy = std::cos(euler.z * 0.5f);
        float sy = std::sin(euler.z * 0.5f);
        float cp = std::cos(euler.y * 0.5f);
        float sp = std::sin(euler.y * 0.5f);
        float cr = std::cos(euler.x * 0.5f);
        float sr = std::sin(euler.x * 0.5f);

        quat q;
        q.w = cr * cp * cy + sr * sp * sy;
        q.x = sr * cp * cy - cr * sp * sy;
        q.y = cr * sp * cy + sr * cp * sy;
        q.z = cr * cp * sy - sr * sp * cy;
        return q;
    }

    static mat4 createTransformMatrix(const vec3& position, const quat& rotation, const vec3& scale) {
        mat4 trans = glm::translate(mat4(1.0f), position);
        mat4 rot = glm::mat4_cast(rotation);
        mat4 scl = glm::scale(mat4(1.0f), scale);
        return trans * rot * scl;
    }

    static float clamp(float value, float min, float max) {
        if (value < min) return min;
        if (value > max) return max;
        return value;
    }

    static vec3 clamp(const vec3& value, float min, float max) {
        return vec3(clamp(value.x, min, max), clamp(value.y, min, max), clamp(value.z, min, max));
    }

    static float lerp(float a, float b, float t) {
        return a + (b - a) * t;
    }

    static vec3 lerp(const vec3& a, const vec3& b, float t) {
        return a + (b - a) * t;
    }
};

}

