#pragma once
#include<cmath>

struct vec3 {
    float x,y,z;
    vec3(){
        this->x = 0;
        this->y = 0;
        this->z = 0;
    }

    vec3(float x, float y, float z){
        this->x = x;
        this->y = y;
        this->z = z;
    }

    float length()const{
        return std::sqrt((x * x) + (y * y)+ (z * z));
    }
};

inline float dot(vec3 v1, vec3 v2) {

    return ((v1.x * v2.x)+(v1.y * v2.y)+(v1.z * v2.z));
}