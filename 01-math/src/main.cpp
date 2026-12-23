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

// ---------------------------------------------------------------------------
// Extra helpers: compare a float, a vec3 or a vec4 with a tolerance.
// ---------------------------------------------------------------------------
static bool nearlyEqual(float a, float b) {
    return std::fabs(a - b) <= 1e-4f;
}

static bool checkFloat(const char* name, float got, float expected) {
    bool ok = nearlyEqual(got, expected);
    std::cout << (ok ? "PASS  " : "FAIL  ") << name;
    if (!ok) std::cout << "   got " << got << ", expected " << expected;
    std::cout << "\n";
    return ok;
}

static bool checkVec3(const char* name, vec3 got, float ex, float ey, float ez) {
    bool ok = nearlyEqual(got.x, ex) && nearlyEqual(got.y, ey) && nearlyEqual(got.z, ez);
    std::cout << (ok ? "PASS  " : "FAIL  ") << name;
    if (!ok) std::cout << "   got " << got.x << " " << got.y << " " << got.z
                       << ", expected " << ex << " " << ey << " " << ez;
    std::cout << "\n";
    return ok;
}

static bool checkVec4(const char* name, vec4 got, float ex, float ey, float ez, float ew) {
    bool ok = nearlyEqual(got.x, ex) && nearlyEqual(got.y, ey) &&
              nearlyEqual(got.z, ez) && nearlyEqual(got.w, ew);
    std::cout << (ok ? "PASS  " : "FAIL  ") << name;
    if (!ok) std::cout << "   got " << got.x << " " << got.y << " " << got.z << " " << got.w
                       << ", expected " << ex << " " << ey << " " << ez << " " << ew;
    std::cout << "\n";
    return ok;
}

static const float HALF_PI = 1.57079632679f;   // 90 degrees in radians

// ---------------------------------------------------------------------------
// vec3: hand-calculated values
// ---------------------------------------------------------------------------
void testVec3() {
    std::cout << "\n-- vec3 --\n";
    vec3 a(1, 2, 3), b(4, 5, 6);

    checkFloat("length (3,4,0) == 5", vec3(3, 4, 0).length(), 5.0f);
    checkFloat("dot(a, b) == 32", dot(a, b), 32.0f);
    checkVec3("cross(a, b)", cross(a, b), -3, 6, -3);
    checkVec3("cross(b, a) is the negative", cross(b, a), 3, -6, 3);
    checkFloat("cross(a, b) is perpendicular to a", dot(cross(a, b), a), 0.0f);
    checkFloat("cross(a, b) is perpendicular to b", dot(cross(a, b), b), 0.0f);
    checkVec3("cross of parallel vectors is zero", cross(a, a * 2.0f), 0, 0, 0);

    checkVec3("normalize (3,4,0)", normalize(vec3(3, 4, 0)), 0.6f, 0.8f, 0.0f);
    checkFloat("normalized length == 1", normalize(a).length(), 1.0f);
    checkVec3("normalize zero vector stays zero (no NaN)", normalize(vec3(0, 0, 0)), 0, 0, 0);

    checkVec3("a + b", a + b, 5, 7, 9);
    checkVec3("b - a", b - a, 3, 3, 3);
    checkVec3("a - a", a - a, 0, 0, 0);
    checkVec3("-a", -a, -1, -2, -3);
    checkVec3("a * 2", a * 2.0f, 2, 4, 6);
    checkVec3("2 * a", 2.0f * a, 2, 4, 6);
    checkVec3("a / 2", a / 2.0f, 0.5f, 1.0f, 1.5f);

    // Dot product as a lighting test: normal (0,1,0) against three lights
    vec3 normal(0, 1, 0);
    checkFloat("light above surface: dot > 0", dot(normal, vec3(0, 5, 0)), 5.0f);
    checkFloat("light level with surface: dot == 0", dot(normal, vec3(5, 0, 0)), 0.0f);
    checkFloat("light below surface: dot < 0", dot(normal, vec3(0, -5, 0)), -5.0f);
}

// ---------------------------------------------------------------------------
// translate / scale / rotate builders
// ---------------------------------------------------------------------------
void testBuilders() {
    std::cout << "\n-- transform builders --\n";

    // Expected matrices (flat, column-major)
    const float translateExpected[16] = { 1, 0, 0, 0,   0, 1, 0, 0,   0, 0, 1, 0,   5, -2, 3, 1 };
    const float scaleExpected[16]     = { 2, 0, 0, 0,   0, 3, 0, 0,   0, 0, 4, 0,   0, 0, 0, 1 };
    const float rotZExpected[16]      = { 0, 1, 0, 0,   -1, 0, 0, 0,   0, 0, 1, 0,   0, 0, 0, 1 };
    const float rotXExpected[16]      = { 1, 0, 0, 0,   0, 0, 1, 0,   0, -1, 0, 0,   0, 0, 0, 1 };
    const float rotYExpected[16]      = { 0, 0, -1, 0,   0, 1, 0, 0,   1, 0, 0, 0,   0, 0, 0, 1 };

    check("translate(5,-2,3)", translate(vec3(5, -2, 3)), translateExpected);
    check("scale(2,3,4)", scale(vec3(2, 3, 4)), scaleExpected);
    check("rotateZ(90 degrees)", rotateZ(HALF_PI), rotZExpected);
    check("rotateX(90 degrees)", rotateX(HALF_PI), rotXExpected);
    check("rotateY(90 degrees)", rotateY(HALF_PI), rotYExpected);

    // Applying them to points
    checkVec4("translate moves a point",
              translate(vec3(5, 0, 0)) * vec4(1, 2, 3, 1), 6, 2, 3, 1);
    checkVec4("translate does NOT move a direction (w = 0)",
              translate(vec3(5, 0, 0)) * vec4(1, 2, 3, 0), 1, 2, 3, 0);
    checkVec4("scale(2,3,4) on (1,1,1)",
              scale(vec3(2, 3, 4)) * vec4(1, 1, 1, 1), 2, 3, 4, 1);

    checkVec4("rotateZ 90: (1,0,0) -> (0,1,0)", rotateZ(HALF_PI) * vec4(1, 0, 0, 1), 0, 1, 0, 1);
    checkVec4("rotateZ 90: (0,1,0) -> (-1,0,0)", rotateZ(HALF_PI) * vec4(0, 1, 0, 1), -1, 0, 0, 1);
    checkVec4("rotateX 90: (0,1,0) -> (0,0,1)", rotateX(HALF_PI) * vec4(0, 1, 0, 1), 0, 0, 1, 1);
    checkVec4("rotateX 90: (0,0,1) -> (0,-1,0)", rotateX(HALF_PI) * vec4(0, 0, 1, 1), 0, -1, 0, 1);
    checkVec4("rotateY 90: (0,0,1) -> (1,0,0)", rotateY(HALF_PI) * vec4(0, 0, 1, 1), 1, 0, 0, 1);
    checkVec4("rotateY 90: (1,0,0) -> (0,0,-1)", rotateY(HALF_PI) * vec4(1, 0, 0, 1), 0, 0, -1, 1);

    // The axis you rotate about does not move
    checkVec4("rotateX leaves the x axis alone", rotateX(1.1f) * vec4(1, 0, 0, 1), 1, 0, 0, 1);
    checkVec4("rotateY leaves the y axis alone", rotateY(1.1f) * vec4(0, 1, 0, 1), 0, 1, 0, 1);
    checkVec4("rotateZ leaves the z axis alone", rotateZ(1.1f) * vec4(0, 0, 1, 1), 0, 0, 1, 1);

    // Four quarter turns come back to the start
    mat4 fullTurn = rotateX(HALF_PI) * rotateX(HALF_PI) * rotateX(HALF_PI) * rotateX(HALF_PI);
    checkVec4("4 x rotateX(90) returns to start", fullTurn * vec4(0, 1, 0, 1), 0, 1, 0, 1);

    // Rotation preserves length
    vec4 rotated = rotateY(0.7f) * vec4(1, 2, 3, 1);
    checkFloat("rotation preserves length",
               vec3(rotated.x, rotated.y, rotated.z).length(), vec3(1, 2, 3).length());
}

// ---------------------------------------------------------------------------
// transpose
// ---------------------------------------------------------------------------
void testTranspose() {
    std::cout << "\n-- transpose --\n";

    const float aData[16] = { 1, 2, 3, 4,   5, 6, 7, 8,   9, 10, 11, 12,   13, 14, 15, 16 };
    const float bData[16] = { 16, 15, 14, 13,   12, 11, 10, 9,   8, 7, 6, 5,   4, 3, 2, 1 };
    // Rows of A's grid become columns: column 0 of the result is (1,5,9,13), and so on.
    const float aTransposed[16] = { 1, 5, 9, 13,   2, 6, 10, 14,   3, 7, 11, 15,   4, 8, 12, 16 };
    const float identity[16] = { 1, 0, 0, 0,   0, 1, 0, 0,   0, 0, 1, 0,   0, 0, 0, 1 };

    mat4 A(aData), B(bData);

    check("transpose(A)", transpose(A), aTransposed);
    check("transpose(transpose(A)) == A", transpose(transpose(A)), aData);
    check("transpose(I) == I", transpose(mat4()), identity);

    // The order flips: transpose(A * B) == transpose(B) * transpose(A)
    mat4 flipped = transpose(B) * transpose(A);
    check("transpose(A*B) == transpose(B)*transpose(A)", transpose(A * B), flipped.data);
}

// ---------------------------------------------------------------------------
// inverse (rotation + translation only)
// ---------------------------------------------------------------------------
void testInverse() {
    std::cout << "\n-- inverse --\n";

    const float identity[16] = { 1, 0, 0, 0,   0, 1, 0, 0,   0, 0, 1, 0,   0, 0, 0, 1 };
    const float inverseTranslate[16] = { 1, 0, 0, 0,   0, 1, 0, 0,   0, 0, 1, 0,   -5, 0, 0, 1 };

    check("inverse(translate(5,0,0)) == translate(-5,0,0)",
          inverseRigid(translate(vec3(5, 0, 0))), inverseTranslate);

    mat4 rot = rotateY(0.7f);
    check("inverse(rotation) == transpose(rotation)", inverseRigid(rot), transpose(rot).data);

    mat4 M = translate(vec3(5, -2, 3)) * rotateY(0.7f) * rotateX(0.3f);
    check("M * inverse(M) == I", M * inverseRigid(M), identity);
    check("inverse(M) * M == I", inverseRigid(M) * M, identity);

    // Send a point through M, then through inverse(M): it must come back unchanged
    vec4 p(1, 2, 3, 1);
    checkVec4("inverse(M) * (M * p) == p", inverseRigid(M) * (M * p), 1, 2, 3, 1);

    // Known limit: inverse does NOT work when the matrix contains a scale.
    // The product below should NOT be the identity; this documents why.
    mat4 withScale = translate(vec3(1, 2, 3)) * scale(vec3(2, 2, 2));
    mat4 shouldNotBeIdentity = withScale * inverseRigid(withScale);
    bool isIdentity = true;
    for (int i = 0; i < 16; i++)
        if (!nearlyEqual(shouldNotBeIdentity.data[i], identity[i])) isIdentity = false;
    std::cout << (!isIdentity ? "PASS  " : "FAIL  ")
              << "inverse is not valid with scale (expected to differ from I)\n";
}

// ---------------------------------------------------------------------------
// composition: T * R * S applies S first, then R, then T
// ---------------------------------------------------------------------------
void testComposition() {
    std::cout << "\n-- composition --\n";

    mat4 T = translate(vec3(5, 0, 0));
    mat4 R = rotateZ(HALF_PI);
    mat4 S = scale(vec3(2, 2, 2));
    vec4 p(1, 0, 0, 1);

    // By hand: scale (1,0,0) -> (2,0,0); rotate 90 about z -> (0,2,0); translate -> (5,2,0)
    checkVec4("(T*R*S) * p == (5,2,0)", (T * R * S) * p, 5, 2, 0, 1);

    // Step by step must give the same answer
    vec4 step = T * (R * (S * p));
    checkVec4("step by step T(R(S p)) == (5,2,0)", step, 5, 2, 0, 1);

    // Reverse order gives a different point: translate (6,0,0); rotate (0,6,0); scale (0,12,0)
    checkVec4("(S*R*T) * p == (0,12,0)  (order matters)", (S * R * T) * p, 0, 12, 0, 1);

    // Matrix multiplication is associative: (T*R)*S == T*(R*S)
    mat4 left = (T * R) * S;
    mat4 right = T * (R * S);
    check("(T*R)*S == T*(R*S)", left, right.data);
}

int main(){

    testMat4Mul();
    testVec3();
    testBuilders();
    testTranspose();
    testInverse();
    testComposition();

    std::cout << "\n-- original vec3 printouts --\n";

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
