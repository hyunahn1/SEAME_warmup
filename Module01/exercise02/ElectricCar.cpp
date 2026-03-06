/**
 * @file ElectricCar.cpp
 * @brief ElectricCar class implementation
 */

#include "ElectricCar.hpp"

// Default constructor
ElectricCar::ElectricCar() 
    : Car("Tesla", "Model S", 2024, "Electric", 670, 250),
      _batteryCapacity(100), 
      _currentCharge(100),
      _range(600),
      _isCharging(false) {
    std::cout << "[ElectricCar] Default constructor" << std::endl;
}

// Parameterized constructor
ElectricCar::ElectricCar(std::string brand, std::string model, int year,
                         int horsepower, int maxSpeed, int batteryCapacity, int range)
    : Car(brand, model, year, "Electric", horsepower, maxSpeed),
      _batteryCapacity(batteryCapacity),
      _currentCharge(100),
      _range(range),
      _isCharging(false) {
    std::cout << "[ElectricCar] Created: " << brand << " " << model << std::endl;
}

// Copy constructor
ElectricCar::ElectricCar(const ElectricCar& other)
    : Car(other),
      _batteryCapacity(other._batteryCapacity),
      _currentCharge(other._currentCharge),
      _range(other._range),
      _isCharging(other._isCharging) {
    std::cout << "[ElectricCar] Copy constructor" << std::endl;
}

// Copy assignment operator
ElectricCar& ElectricCar::operator=(const ElectricCar& other) {
    std::cout << "[ElectricCar] Copy assignment operator" << std::endl;
    if (this != &other) {
        Car::operator=(other);
        _batteryCapacity = other._batteryCapacity;
        _currentCharge = other._currentCharge;
        _range = other._range;
        _isCharging = other._isCharging;
    }
    return *this;
}

// Destructor
ElectricCar::~ElectricCar() {
    std::cout << "[ElectricCar] Destructor" << std::endl;
}

// Start electric car
void ElectricCar::start() {
    if (_currentCharge > 0) {
        std::cout << "Starting Electric Car: " << _brand << " " << _model << "..." << std::endl;
        std::cout << "Silent electric mode activated! (No engine sound)" << std::endl;
        _engine.startEngine();  // Electric motor
        _isRunning = true;
    } else {
        std::cout << "Cannot start: Battery is empty! Please charge." << std::endl;
    }
}

// Stop electric car
void ElectricCar::stop() {
    std::cout << "Stopping " << _brand << " " << _model << "..." << std::endl;
    _currentSpeed = 0;
    _engine.stopEngine();
    _isRunning = false;
}

// Display electric car info
void ElectricCar::display() const {
    std::cout << "==============================" << std::endl;
    std::cout << "ELECTRIC CAR Information:" << std::endl;
    std::cout << "   Brand: " << _brand << std::endl;
    std::cout << "   Model: " << _model << std::endl;
    std::cout << "   Year: " << _year << std::endl;
    std::cout << "   Motor: Electric (" << _engine.getHorsepower() << " HP)" << std::endl;
    std::cout << "   Speed: " << _currentSpeed << "/" << _maxSpeed << " km/h" << std::endl;
    std::cout << "   Battery: " << _currentCharge << "%" << std::endl;
    std::cout << "   Capacity: " << _batteryCapacity << " kWh" << std::endl;
    std::cout << "   Range: " << _range << " km" << std::endl;
    std::cout << "   Charging: " << (_isCharging ? "Yes" : "No") << std::endl;
    std::cout << "   Status: " << (_isRunning ? "Running" : "Stopped") << std::endl;
    std::cout << "==============================" << std::endl;
}

// Electric honk (silent)
void ElectricCar::honk() const {
    std::cout << _brand << " " << _model << ": *silent beep* (eco-friendly)" << std::endl;
}

// Charge battery
void ElectricCar::charge(int percentage) {
    if (_isCharging) {
        std::cout << "Already charging!" << std::endl;
        return;
    }
    
    _isCharging = true;
    std::cout << "Charging " << _brand << " " << _model << "..." << std::endl;
    
    _currentCharge += percentage;
    if (_currentCharge > 100) {
        _currentCharge = 100;
    }
    
    std::cout << "Battery charged to: " << _currentCharge << "%" << std::endl;
    _isCharging = false;
}

// Check battery
void ElectricCar::checkBattery() const {
    std::cout << "Battery Status:" << std::endl;
    std::cout << "   Charge: " << _currentCharge << "%" << std::endl;
    std::cout << "   Capacity: " << _batteryCapacity << " kWh" << std::endl;
    std::cout << "   Estimated Range: " << (_range * _currentCharge / 100) << " km" << std::endl;
    
    if (_currentCharge < 20) {
        std::cout << "   WARNING: Low battery!" << std::endl;
    } else if (_currentCharge < 50) {
        std::cout << "   Consider charging soon" << std::endl;
    } else {
        std::cout << "   Battery level good" << std::endl;
    }
}

// Eco mode
void ElectricCar::ecoMode() {
    std::cout << "ECO MODE ACTIVATED!" << std::endl;
    std::cout << "   - Reduced power consumption" << std::endl;
    std::cout << "   - Extended range" << std::endl;
    std::cout << "   - Gentle acceleration" << std::endl;
}

// Getters
int ElectricCar::getBatteryCapacity() const { return _batteryCapacity; }
int ElectricCar::getCurrentCharge() const { return _currentCharge; }
int ElectricCar::getRange() const { return _range; }
bool ElectricCar::isCharging() const { return _isCharging; }

