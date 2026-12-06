#include "Car.h"
#include <iostream>
#include <chrono>
#include <thread>
//ideas
// The lead cars inital speed will set the speed for the following cars, and once all cars are at the same speed, given they are at a safe distance, they will all accelerate together. If the lead car slows down, the following cars will also slow down to maintain a safe distance. If a car is too close to the car in front, it will decelerate to maintain a safe distance.
// Would probably work well in tunnels as there are no exits.
// Still need to figure out what happens when a car needs to merge into the lane, and how to handle that. Maybe the car in front will slow down to let the merging car in, and then speed back up once the merging car is in front of it. Or maybe the merging car will have to wait until there is a safe distance to merge into. This would be a good place for AI to come in and make decisions based on the situation.
// Still need to figure out what happens when a car needs to exit the road.
// Idea is that there will be opening lanes at a certain point on the road, and after the cars have merged into it, it is closed off from other people trying to merge into it (barricades).
int main(){
    Simulation sim;
    sim.addCar(50.0, 10.0, 4.2, "Toyota", "Camry");
    sim.addCar(39.0, 12.0, 3.3, "Honda", "Civic");
    while (true) {
        sim.update(1.0); // Update the simulation with a time step of 1.0 seconds
        // Access the first car in the simulation (index 0)
        const Car& leadCar = sim.Cars[0];
        const Car& followingCar1 = sim.Cars[1];
        
        std::cout << "Lead Car: Distance: " << leadCar.distance << " m | ";
        std::cout << "Speed: " << leadCar.speed << " km/h | ";
        std::cout << "Acceleration: " << leadCar.acceleration << " m/s^2 | ";
        std::cout << "Minimum Safe Distance: " << leadCar.getMinSafeDistance() << " m | ";
        std::cout << "Is Too Close: " << (leadCar.isTooClose() ? "Yes" : "No") << '\n';
        std::cout << "Following Car 1: Distance: " << followingCar1.distance << " m | ";
        std::cout << "Speed: " << followingCar1.speed << " km/h | ";
        std::cout << "Acceleration: " << followingCar1.acceleration << " m/s^2 | ";
        std::cout << "Minimum Safe Distance: " << followingCar1.getMinSafeDistance() << " m | ";
        std::cout << "Is Too Close: " << (followingCar1.isTooClose() ? "Yes" : "No") << '\n' << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    };
    return 0;
}