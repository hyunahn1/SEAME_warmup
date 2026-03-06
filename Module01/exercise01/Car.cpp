/**
 * @file Car.cpp
 * @brief Car class implementation
 */

#include "Car.hpp"

// Default constructor
Car::Car() : make("Unknown"), model("Unknown"), year(0) {
    std::cout << "Car default constructor called" << std::endl;
}

// Parameterized constructor
Car::Car(std::string m, std::string mod, int y) : make(m), model(mod), year(y) {
    std::cout << "Car parameterized constructor called for " << make << " " << model << std::endl;
}

// Copy constructor
Car::Car(const Car& other) : make(other.make), model(other.model), year(other.year) {
    std::cout << "Car copy constructor called" << std::endl;
}

// Copy assignment operator
Car& Car::operator=(const Car& other) {
    std::cout << "Car copy assignment operator called" << std::endl;
    // Check for self-assignment
    if (this != &other) { 
        make = other.make;
        model = other.model;
        year = other.year;
    }
    return *this;
}

// Virtual destructor
Car::~Car() {
    std::cout << "Car destructor called for " << make << " " << model << std::endl;
}

// Setter: Set car make
void Car::setMake(std::string m) {
    make = m;
}

// Setter: Set car model
void Car::setModel(std::string m) {
    model = m;
}

// Setter: Set car year
void Car::setYear(int y) {
    year = y;
}

// Getter: Get car make
std::string Car::getMake() const {
    return make;
}

// Getter: Get car model
std::string Car::getModel() const {
    return model;
}

// Getter: Get car year
int Car::getYear() const {
    return year;
}

// Drive the car
void Car::drive() {
    std::cout << "Driving " << make << " " << model << " " << year << " edition" << std::endl;
}
