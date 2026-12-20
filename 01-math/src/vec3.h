#pragma once
#include<cmath>
#include<cassert>

struct vec3 {
    float x, y, z;

    vec3() : x(0), y(0), z(0) {}
    vec3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    float length() const {
        return std::sqrt((x * x) + (y * y) + (z * z));
    }
};

inline float dot(vec3 v1, vec3 v2) {
    return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);
}

inline vec3 cross(vec3 v1, vec3 v2) {
    return vec3(
        (v1.y * v2.z) - (v1.z * v2.y),
        -((v1.x * v2.z) - (v1.z * v2.x)),
        (v1.x * v2.y) - (v1.y * v2.x)
    );
}

// Returns a unit-length vector pointing the same way.
// The zero vector has no direction, so it is returned unchanged (no NaN).
inline vec3 normalize(vec3 v) {
    float len = v.length();
    if (len == 0) {
        return vec3();
    }
    return vec3(v.x / len, v.y / len, v.z / len);
}

inline vec3 operator+(vec3 v1, vec3 v2) {
    return vec3(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
}

inline vec3 operator-(vec3 v1, vec3 v2) {
    return vec3(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
}

inline vec3 operator-(vec3 v) {
    return vec3(-v.x, -v.y, -v.z);
}

inline vec3 operator*(vec3 v, float scalar) {
    return vec3(v.x * scalar, v.y * scalar, v.z * scalar);
}

inline vec3 operator*(float scalar, vec3 v) {
    return v * scalar;
}

inline vec3 operator/(vec3 v, float scalar) {
    assert(scalar != 0 && "Cannot divide by 0");
    return vec3(v.x / scalar, v.y / scalar, v.z / scalar);
}
