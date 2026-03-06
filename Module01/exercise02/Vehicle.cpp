/**
 * @file Vehicle.cpp
 * @brief Vehicle class implementation
 */

#include "Vehicle.hpp"

// Default constructor
Vehicle::Vehicle() : _brand("Unknown"), _model("Unknown"), _year(0), _isRunning(false) {
    std::cout << "[Vehicle] Default constructor called" << std::endl;
}

// Parameterized constructor
Vehicle::Vehicle(std::string brand, std::string model, int year) 
    : _brand(brand), _model(model), _year(year), _isRunning(false) {
    std::cout << "[Vehicle] Parameterized constructor: " << _brand << " " << _model << std::endl;
}

// Copy constructor
Vehicle::Vehicle(const Vehicle& other) 
    : _brand(other._brand), _model(other._model), _year(other._year), _isRunning(other._isRunning) {
    std::cout << "[Vehicle] Copy constructor" << std::endl;
}

// Copy assignment operator
Vehicle& Vehicle::operator=(const Vehicle& other) {
    std::cout << "[Vehicle] Copy assignment operator" << std::endl;
    if (this != &other) {
        _brand = other._brand;
        _model = other._model;
        _year = other._year;
        _isRunning = other._isRunning;
    }
    return *this;
}

// Destructor
Vehicle::~Vehicle() {
    std::cout << "[Vehicle] Destructor: " << _brand << " " << _model << std::endl;
}

// Getters
std::string Vehicle::getBrand() const { return _brand; }
std::string Vehicle::getModel() const { return _model; }
int Vehicle::getYear() const { return _year; }
bool Vehicle::isRunning() const { return _isRunning; }

// Setters
void Vehicle::setBrand(std::string brand) { _brand = brand; }
void Vehicle::setModel(std::string model) { _model = model; }
void Vehicle::setYear(int year) { _year = year; }

// Honk (virtual with default implementation)
void Vehicle::honk() const {
    std::cout << "Beep beep!" << std::endl;
}

