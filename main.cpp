#include "Car.h"
#include <iostream>
#include <chrono>
#include <thread>

int main(){
    Car myCar;
    myCar.speed = 60.0;
    Drive(myCar);
    while (true) {
        Drive(myCar);
        std::cout << myCar.distance << '\n';
        std::this_thread::sleep_for(std::chrono::seconds(1));
    };
    return 0;
}