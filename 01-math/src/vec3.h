#pragma once
#include<cmath>
#include<cassert>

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

inline vec3 cross(vec3 v1, vec3 v2){
    vec3 vector;
    vector.x = (v1.y * v2.z) - (v1.z * v2.y);
    vector.y = -((v1.x * v2.z) - (v1.z * v2.x));
    vector.z = (v1.x * v2.y) - (v1.y * v2.x);

    return vector;
}

inline vec3 normalize(vec3 v){
    vec3 vector;
    float length = v.length();
    if(length == 0){
        vector.x = 0;
        vector.y = 0;
        vector.z = 0;
    }
    else{
        vector.x = v.x / length;
        vector.y = v.y / length;
        vector.z = v.z / length;

    }
    return vector;
}
inline vec3 operator+(vec3 v1, vec3 v2){

    vec3 v;
    v.x = v1.x + v2.x;
    v.y = v1.y + v2.y;
    v.z = v1.z + v2.z;

    return v;
}

inline vec3 operator-(vec3 v1, vec3 v2){

    vec3 v;
    v.x = v1.x - v2.x;
    v.y = v1.y - v2.y;
    v.z = v1.z - v2.z;

    return v;
}

inline vec3 operator-(vec3 v){

    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;

    return v;
}

inline vec3 operator*(vec3 v1, float scaler){

    vec3 v;
    v.x = v1.x * scaler;
    v.y = v1.y * scaler;
    v.z = v1.z * scaler;

    return v;
}

inline vec3 operator*(float scaler, vec3 v1){

    vec3 v;
    v.x = v1.x * scaler;
    v.y = v1.y * scaler;
    v.z = v1.z * scaler;

    return v;
}

inline vec3 operator/(vec3 v1, float scaler){

    vec3 v;
    assert(scaler != 0 && "Cannot divide by 0");

    v.x = v1.x / scaler;
    v.y = v1.y / scaler;
    v.z = v1.z / scaler;

    return v;
}
