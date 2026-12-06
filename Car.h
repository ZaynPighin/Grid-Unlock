#include <string>
#include <vector>
#include <algorithm>

struct Car {
    public:
        double speed; // km/h
        double distance; // m
        double acceleration; // m/s^2
        double initial_acceleration; // Store the initial acceleration for deceleration calculations (m/s^2)
        double speed_gap; // The speed gap between the car and the car in front (km/h). Should be 2 seconds minimum safe distance.
        Car(){
            speed= 0.0;
            distance= 0.0;
            acceleration= 0.0;
            initial_acceleration= 0.0;
            speed_gap= 0.0;
            make= "Unknown";
            model= "Unknown";
        }
        Car(double s, double d, double a, std::string mk, std::string mdl){
            speed = s;
            distance = d;
            acceleration = a;
            initial_acceleration = a;
            make = mk;
            model = mdl;
        }
        double getMinSafeDistance() const {
            return speed * 2.0;
        }
        bool isTooClose() const {
            return speed_gap < getMinSafeDistance();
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

    void addCar(double s, double d, double a, std::string mk, std::string mdl) {
        Car newCar(s, d, a, mk, mdl);
        Cars.emplace_back(newCar);
        CarIDs.push_back(Cars.size()); // Gives each car a unique ID (1, 2, 3...)s
    }

    void update(double deltaTime) {
        elapsedTime += deltaTime;

        // Calculate shared progress (0.0 to 1.0 over 4.0 seconds)
        double progress = std::clamp(elapsedTime / 4.0, 0.0, 1.0);

        for (Car& car : Cars) {
            car.acceleration = car.initial_acceleration * (1.0 - progress);
            car.speed += car.acceleration * deltaTime;
            car.distance += car.speed * deltaTime;
        }
        for (size_t i = 0; i < Cars.size(); i++) {
            double safeDist = Cars[i].getMinSafeDistance(); // Automatically calculates Cars[i].speed * 2.0
    
            if (Cars[i].isTooClose()) {
                // React to being too close!
            }
        }
    }
    void setInitialSpeed(double speed) {
        if (!Cars.empty()) {
            Cars[0].speed = speed; // Set the speed of the lead car
        for (Car & car : Cars) {
            car.acceleration = (Cars[0].speed - car.speed) / 4.0; // Set the acceleration of each car to reach the lead car's speed in 4 seconds (a=(v-u)/t)
        }
    }
};