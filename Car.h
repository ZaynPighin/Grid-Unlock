#include <string>
#include <vector>
#include <algorithm>

struct Car {
    public:
        double speed;
        double distance;
        double acceleration;
        double initial_acceleration; // Store the initial acceleration for deceleration calculations
        Car(){
            speed= 0.0;
            distance= 0.0;
            acceleration= 0.0;
            initial_acceleration= 0.0;
            make= "Unknown";
            model= "Unknown";
        }
        Car(double s, double a, std::string mk, std::string mdl){
            speed = s;
            acceleration = a;
            initial_acceleration = a;
            make = mk;
            model = mdl;
        }
    private:
        std::string make;
        std::string model;
    
};
void Drive(Car& car) {
    // Function to simulate driving the car
    // This is a placeholder for actual driving logic
    car.distance += car.speed * 0.1; // Example: distance increases based on speed
}

void Accelerate(Car& car, double amount) {
    // Function to accelerate the car
    car.speed += amount;
}

void StartDeceleration(Car& car, double a) {
    double progress = (car.speed - 0.0) / (car.speed + a); // Example calculation for deceleration progress
    progress = std::max(0.0, std::min(1.0, progress));
    car.acceleration = a * (1.0 - progress);
}
// minimum safe distance for a car to avoid collision is ideally 2 seconds behind the car in front, which can be calculated based on the speed of the car. The formula for minimum safe distance is:
// minimum_safe_distance = speed * 2 (in meters per second)

// Keep the master list of cars in a separate manager struct
struct Simulation {
    std::vector<Car> Cars;
    std::vector<int> CarIDs; // Vector to store car IDs, also works as an amount of cars in the simulation
    double elapsedTime = 0.0;

    void addCar(double s, double a, std::string mk, std::string mdl) {
        Car newCar(s, a, mk, mdl);
        Cars.emplace_back(newCar);
        CarIDs.push_back(Cars.size()); // Gives each car a unique ID (1, 2, 3...)s
    }

    void update(double deltaTime) {
        elapsedTime += deltaTime;

        // Calculate shared progress (0.0 to 1.0 over 2.0 seconds)
        double progress = std::clamp(elapsedTime / 2.0, 0.0, 1.0);

        for (Car& car : Cars) {
            car.acceleration = car.initial_acceleration * (1.0 - progress);
            car.speed += car.acceleration * deltaTime;
            car.distance += car.speed * deltaTime;
        }
    }
};