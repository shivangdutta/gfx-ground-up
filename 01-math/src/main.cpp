#include<iostream>
#include"vec3.h"

int main(){

    vec3 myVector1(3,4,0);
    vec3 myVector2(0,0,0);

    std::cout<<"Vector 1 length: "<<myVector1.length()<<"\n";
    std::cout<<"Vector 2 length: "<<myVector2.length()<<"\n";

    // std::cout<<"Dot product of v1 and v2: "<<dot(myVector1, myVector2)<<"\n";
    // vec3 crossProd1 = cross(myVector1, myVector2);
    // std::cout<<"Cross product of v1 and v2: "<<crossProd1.x<<" "<<crossProd1.y<<" "<<crossProd1.z<<"\n";
    // vec3 crossProd2 = cross(myVector2, myVector1);
    // std::cout<<"Cross product of v2 and v1: "<<crossProd2.x<<" "<<crossProd2.y<<" "<<crossProd2.z<<"\n";

    myVector1 = normalize(myVector1);
    myVector2 = normalize(myVector2);

    std::cout<<"Normalized vec 1 "<<myVector1.x<<" "<<myVector1.y<<" "<<myVector1.z<<"\n";
    std::cout<<"Normalized vec 2 "<<myVector2.x<<" "<<myVector2.y<<" "<<myVector2.z<<"\n";
    return 0;
}


