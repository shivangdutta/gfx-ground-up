#pragma once
#include<cmath>
#include"vec4.h"

// Column-major 4x4 matrix: element (row, col) lives at data[col * 4 + row].
// The translation part is data[12], data[13], data[14].
struct mat4{

    float data[16];

    // Identity matrix.
    mat4(){
        for(int col = 0; col < 4; col++){
            for(int row = 0; row < 4; row++){
                data[col * 4 + row] = (row == col) ? 1.0f : 0.0f;
            }
        }
    }

    mat4(const float arr[16]){
        for(int i = 0; i < 16; i++){
            data[i] = arr[i];
        }
    }
};

inline vec4 operator*(const mat4& matrix, vec4 v){
    vec4 result;

    result.x = matrix.data[0 + 0 * 4] * v.x + matrix.data[0 + 1 * 4] * v.y + matrix.data[0 + 2 * 4] * v.z + matrix.data[0 + 3 * 4] * v.w;
    result.y = matrix.data[1 + 0 * 4] * v.x + matrix.data[1 + 1 * 4] * v.y + matrix.data[1 + 2 * 4] * v.z + matrix.data[1 + 3 * 4] * v.w;
    result.z = matrix.data[2 + 0 * 4] * v.x + matrix.data[2 + 1 * 4] * v.y + matrix.data[2 + 2 * 4] * v.z + matrix.data[2 + 3 * 4] * v.w;
    result.w = matrix.data[3 + 0 * 4] * v.x + matrix.data[3 + 1 * 4] * v.y + matrix.data[3 + 2 * 4] * v.z + matrix.data[3 + 3 * 4] * v.w;

    return result;
}

// result(row, col) = sum over k of m1(row, k) * m2(k, col)
inline mat4 operator*(const mat4& m1, const mat4& m2){
    mat4 result;

    for(int row = 0; row < 4; row++){
        for(int col = 0; col < 4; col++){
            float sum = 0;
            for(int k = 0; k < 4; k++){
                sum += m1.data[k * 4 + row] * m2.data[k + col * 4];
            }
            result.data[row + col * 4] = sum;
        }
    }

    return result;
}

inline mat4 translate(vec3 offset){
    mat4 result;

    result.data[0 + 3 * 4] = offset.x;
    result.data[1 + 3 * 4] = offset.y;
    result.data[2 + 3 * 4] = offset.z;

    return result;
}

inline mat4 scale(vec3 factors){
    mat4 result;

    result.data[0 + 0 * 4] = factors.x;
    result.data[1 + 1 * 4] = factors.y;
    result.data[2 + 2 * 4] = factors.z;

    return result;
}

// Rotations are counter-clockwise (right-handed) and take radians.
inline mat4 rotateX(float radians){
    mat4 result;

    float c = std::cos(radians);
    float s = std::sin(radians);

    result.data[1 + 1 * 4] = c;
    result.data[2 + 1 * 4] = s;
    result.data[1 + 2 * 4] = -s;
    result.data[2 + 2 * 4] = c;

    return result;
}

inline mat4 rotateY(float radians){
    mat4 result;

    float c = std::cos(radians);
    float s = std::sin(radians);

    result.data[0 + 0 * 4] = c;
    result.data[2 + 0 * 4] = -s;
    result.data[0 + 2 * 4] = s;
    result.data[2 + 2 * 4] = c;

    return result;
}

inline mat4 rotateZ(float radians){
    mat4 result;

    float c = std::cos(radians);
    float s = std::sin(radians);

    result.data[0 + 0 * 4] = c;
    result.data[1 + 0 * 4] = s;
    result.data[0 + 1 * 4] = -s;
    result.data[1 + 1 * 4] = c;

    return result;
}

// Swaps rows and columns. Only the upper triangle is visited so each pair swaps once.
inline mat4 transpose(mat4 matrix){

    for(int row = 0; row < 4; row++){
        for(int col = row + 1; col < 4; col++){
            float temp = matrix.data[col * 4 + row];
            matrix.data[col * 4 + row] = matrix.data[col + row * 4];
            matrix.data[col + row * 4] = temp;
        }
    }

    return matrix;
}

// Inverse of a rigid transform: rotation + translation only.
// NOT valid if the matrix contains scale or shear.
// inverseRigid(R then T) = transpose(R) * translate(-t)
inline mat4 inverseRigid(const mat4& matrix){

    // R: the matrix with its translation removed.
    mat4 rotation = matrix;
    rotation.data[0 + 3 * 4] = 0;
    rotation.data[1 + 3 * 4] = 0;
    rotation.data[2 + 3 * 4] = 0;

    vec3 t(matrix.data[0 + 3 * 4], matrix.data[1 + 3 * 4], matrix.data[2 + 3 * 4]);

    return transpose(rotation) * translate(-t);
}
