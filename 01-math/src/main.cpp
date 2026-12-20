#include<iostream>
#include<cmath>
#include"vec3.h"
#include"mat4.h"

static bool check(const char* name, const mat4& got, const float (&expected)[16]) {
    bool ok = true;
    for (int i = 0; i < 16; i++)
        if (std::fabs(got.data[i] - expected[i]) > 1e-4f) ok = false;
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << "\n";
    if (!ok) {
        // print rows (data is column-major: element (row, col) = data[col*4 + row])
        for (int row = 0; row < 4; row++) {
            for (int col = 0; col < 4; col++) std::cout << got.data[col * 4 + row] << "\t";
            std::cout << "\n";
        }
    }
    return ok;
}

void testMat4Mul() {
    // Inputs (flat, column-major)
    const float aData[16] = { 1, 2, 3, 4,   5, 6, 7, 8,   9, 10, 11, 12,   13, 14, 15, 16 };
    const float bData[16] = { 16, 15, 14, 13,   12, 11, 10, 9,   8, 7, 6, 5,   4, 3, 2, 1 };
    const float sData[16] = { 2, 0, 0, 0,   0, 2, 0, 0,   0, 0, 2, 0,   0, 0, 0, 1 };  // scale by 2
    const float tData[16] = { 1, 0, 0, 0,   0, 1, 0, 0,   0, 0, 1, 0,   5, 0, 0, 1 };  // translate x by 5

    // Expected results (flat, column-major)
    const float aTimesB[16] = { 386, 444, 502, 560,   274, 316, 358, 400,   162, 188, 214, 240,   50, 60, 70, 80 };
    const float bTimesA[16] = { 80, 70, 60, 50,   240, 214, 188, 162,   400, 358, 316, 274,   560, 502, 444, 386 };
    const float identity[16] = { 1, 0, 0, 0,   0, 1, 0, 0,   0, 0, 1, 0,   0, 0, 0, 1 };
    const float tTimesS[16] = { 2, 0, 0, 0,   0, 2, 0, 0,   0, 0, 2, 0,   5, 0, 0, 1 };
    const float sTimesT[16] = { 2, 0, 0, 0,   0, 2, 0, 0,   0, 0, 2, 0,   10, 0, 0, 1 };

    mat4 A(aData), B(bData), S(sData), T(tData), I;

    check("I * I == I", I * I, identity);
    check("A * I == A", A * I, aData);
    check("I * A == A", I * A, aData);
    check("A * B", A * B, aTimesB);
    check("B * A", B * A, bTimesA);
    check("T * S", T * S, tTimesS);
    check("S * T", S * T, sTimesT);

    // Order matters: apply each to the point (1,0,0,1)
    vec4 p(1, 0, 0, 1);
    vec4 r1 = (T * S) * p;   // expect 7 0 0 1
    vec4 r2 = (S * T) * p;   // expect 12 0 0 1
    std::cout << "(T*S)*p = " << r1.x << " " << r1.y << " " << r1.z << " " << r1.w << "   expect 7 0 0 1\n";
    std::cout << "(S*T)*p = " << r2.x << " " << r2.y << " " << r2.z << " " << r2.w << "   expect 12 0 0 1\n";
}

int main(){

    testMat4Mul();

    vec3 myVector1(1,2,3);
    vec3 myVector2(4,5,6);

    std::cout<<"Vector 1 length: "<<myVector1.length()<<"\n";
    std::cout<<"Vector 2 length: "<<myVector2.length()<<"\n";

    float scalar = 2.0f;

    vec3 diffVec = myVector1 - myVector2;
    vec3 addVec = myVector1 + myVector2;
    vec3 scaledVec = myVector1 * scalar;
    vec3 scaledVec2 = scalar * myVector1;
    vec3 divVec = myVector1 / scalar;

    std::cout<<"V1 - V2: "<<diffVec.x<<" "<<diffVec.y<<" "<<diffVec.z<<"\n";
    std::cout<<"V1 + V2: "<<addVec.x<<" "<<addVec.y<<" "<<addVec.z<<"\n";
    std::cout<<"V1 * 2 : "<<scaledVec.x<<" "<<scaledVec.y<<" "<<scaledVec.z<<"\n";
    std::cout<<"2 * V1 : "<<scaledVec2.x<<" "<<scaledVec2.y<<" "<<scaledVec2.z<<"\n";
    std::cout<<"V1 / 2 : "<<divVec.x<<" "<<divVec.y<<" "<<divVec.z<<"\n";

    return 0;
}
