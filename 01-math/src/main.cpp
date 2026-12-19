#include<iostream>
#include"vec3.h"

int main(){

    vec3 myVector1(1,2,3);
    vec3 myVector2(4,5,6);

    std::cout<<"Vector 1 length: "<<myVector1.length()<<"\n";
    std::cout<<"Vector 2 length: "<<myVector2.length()<<"\n";

    float scaler = 2.0f;

    vec3 diffVec = myVector1 - myVector2;
    vec3 addVec = myVector1 + myVector2;
    vec3 scaledVec = myVector1 * scaler;
    vec3 scaledVec2 = scaler * myVector1;
    vec3 divVec = myVector1 / scaler;

    std::cout<<"V1 - V2: "<<diffVec.x<<" "<<diffVec.y<<" "<<diffVec.z<<"\n";
    std::cout<<"V1 + V2: "<<addVec.x<<" "<<addVec.y<<" "<<addVec.z<<"\n";
    std::cout<<"V1 * 2 : "<<scaledVec.x<<" "<<scaledVec.y<<" "<<scaledVec.z<<"\n";
    std::cout<<"2 * V1 : "<<scaledVec2.x<<" "<<scaledVec2.y<<" "<<scaledVec2.z<<"\n";
    std::cout<<"V1 / 2 : "<<divVec.x<<" "<<divVec.y<<" "<<divVec.z<<"\n";

    return 0;
}


