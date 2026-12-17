#include<iostream>
#include"vec3.h"

int main(){

    vec3 myVector1(0,1,0);
    vec3 myVector2(0,-5,0);

    std::cout<<"Vector 1 length: "<<myVector1.length()<<"\n";
    std::cout<<"Vector 2 length: "<<myVector2.length()<<"\n";

    std::cout<<"Dot product of v1 and v2: "<<dot(myVector1, myVector2)<<"\n";

    return 0;
}


