/**
 * @file SportsCar.cpp
 * @brief SportsCar class implementation
 */

#include "SportsCar.hpp"

// Default constructor
SportsCar::SportsCar() : Car(), topSpeed(0) {
    std::cout << "SportsCar default constructor called" << std::endl;
}

// Parameterized constructor
SportsCar::SportsCar(std::string m, std::string mod, int y, int ts) 
    : Car(m, mod, y), topSpeed(ts) {
    std::cout << "SportsCar parameterized constructor called" << std::endl;
}

// Copy constructor
SportsCar::SportsCar(const SportsCar& other) 
    : Car(other), topSpeed(other.topSpeed) {
    std::cout << "SportsCar copy constructor called" << std::endl;
}

// Copy assignment operator
SportsCar& SportsCar::operator=(const SportsCar& other) {
    std::cout << "SportsCar copy assignment operator called" << std::endl;
    // Check for self-assignment
    if (this != &other) {
        Car::operator=(other);  // Call base class assignment
        topSpeed = other.topSpeed;
    }
    return *this;
}

// Destructor
SportsCar::~SportsCar() {
    std::cout << "SportsCar destructor called" << std::endl;
}

// Setter: Set top speed
void SportsCar::setTopSpeed(int ts) {
    topSpeed = ts;
}

// Getter: Get top speed
int SportsCar::getTopSpeed() const {
    return topSpeed;
}

// Override drive method
void SportsCar::drive() {
    // Call base class drive method
    Car::drive();
    // Add sports car specific information
    std::cout << "  → Top Speed: " << topSpeed << " km/h" << std::endl;
}

