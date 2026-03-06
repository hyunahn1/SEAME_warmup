/**
 * @file SportsCar.cpp
 * @brief SportsCar class implementation
 */

#include "SportsCar.hpp"

// Default constructor
SportsCar::SportsCar() : Car(), _topSpeed(300), _turboMode(false) {
    std::cout << "[SportsCar] Default constructor" << std::endl;
}

// Parameterized constructor
SportsCar::SportsCar(std::string brand, std::string model, int year,
                     std::string engineType, int horsepower, int maxSpeed, int topSpeed)
    : Car(brand, model, year, engineType, horsepower, maxSpeed),
      _topSpeed(topSpeed),
      _turboMode(false) {
    std::cout << "[SportsCar] Created: " << brand << " " << model << std::endl;
}

// Copy constructor
SportsCar::SportsCar(const SportsCar& other)
    : Car(other), _topSpeed(other._topSpeed), _turboMode(other._turboMode) {
    std::cout << "[SportsCar] Copy constructor" << std::endl;
}

// Copy assignment operator
SportsCar& SportsCar::operator=(const SportsCar& other) {
    std::cout << "[SportsCar] Copy assignment operator" << std::endl;
    if (this != &other) {
        Car::operator=(other);
        _topSpeed = other._topSpeed;
        _turboMode = other._turboMode;
    }
    return *this;
}

// Destructor
SportsCar::~SportsCar() {
    std::cout << "[SportsCar] Destructor" << std::endl;
}

// Start with sports mode
void SportsCar::start() {
    std::cout << "  Starting Sports Car: " << _brand << " " << _model << "..." << std::endl;
    std::cout << "  SPORT MODE ACTIVATED!" << std::endl;
    _engine.startEngine();
    _engine.revEngine();
    _isRunning = true;
}

// Display sports car info
void SportsCar::display() const {
    std::cout << "==============================" << std::endl;
    std::cout << "SPORTS CAR Information:" << std::endl;
    std::cout << "   Brand: " << _brand << std::endl;
    std::cout << "   Model: " << _model << std::endl;
    std::cout << "   Year: " << _year << std::endl;
    std::cout << "   Engine: " << _engine.getType() << " (" << _engine.getHorsepower() << " HP)" << std::endl;
    std::cout << "   Speed: " << _currentSpeed << "/" << _maxSpeed << " km/h" << std::endl;
    std::cout << "   Top Speed: " << _topSpeed << " km/h" << std::endl;
    std::cout << "   Turbo: " << (_turboMode ? "ACTIVE" : "Inactive") << std::endl;
    std::cout << "   Status: " << (_isRunning ? "Running" : "Stopped") << std::endl;
    std::cout << "==============================" << std::endl;
}

// Sports car honk
void SportsCar::honk() const {
    std::cout << " " << _brand << " " << _model << ": BEEP BEEP BEEEEEEP! " << std::endl;
}

// Activate turbo
void SportsCar::activateTurbo() {
    if (!_turboMode) {
        _turboMode = true;
        std::cout << "TURBO ACTIVATED! Maximum power!" << std::endl;
        _engine.revEngine();
    } else {
        std::cout << "Turbo is already active!" << std::endl;
    }
}

// Deactivate turbo
void SportsCar::deactivateTurbo() {
    if (_turboMode) {
        _turboMode = false;
        std::cout << "  Turbo deactivated" << std::endl;
    } else {
        std::cout << "  Turbo is already off!" << std::endl;
    }
}

// Drift mode
void SportsCar::driftMode() {
    if (_isRunning && _currentSpeed > 50) {
        std::cout << " DRIFT MODE! Tokyo Drift style! " << std::endl;
    } else if (!_isRunning) {
        std::cout << " Cannot drift: Car is not running!" << std::endl;
    } else {
        std::cout << " Speed too low for drifting! Need at least 50 km/h" << std::endl;
    }
}

// Getters
int SportsCar::getTopSpeed() const { return _topSpeed; }
bool SportsCar::isTurboActive() const { return _turboMode; }

