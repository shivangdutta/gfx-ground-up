#pragma once
#include"vec3.h"

struct vec4 {
    float x, y, z, w;

    // Defaults to the origin as a point (w = 1).
    vec4() : x(0), y(0), z(0), w(1) {}
    vec4(float px, float py, float pz, float pw) : x(px), y(py), z(pz), w(pw) {}
    vec4(vec3 v, float pw) : x(v.x), y(v.y), z(v.z), w(pw) {}
};
