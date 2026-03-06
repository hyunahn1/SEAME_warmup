/**
 * @file Car.cpp
 * @brief Car class implementation
 */

#include "Car.hpp"

// Default constructor
Car::Car() : Vehicle(), _engine(), _currentSpeed(0), _maxSpeed(200) {
    std::cout << "[Car] Default constructor" << std::endl;
}

// Parameterized constructor
Car::Car(std::string brand, std::string model, int year,
         std::string engineType, int horsepower, int maxSpeed)
    : Vehicle(brand, model, year), 
      _engine(engineType, horsepower), 
      _currentSpeed(0), 
      _maxSpeed(maxSpeed) {
    std::cout << "[Car] Parameterized constructor: " << brand << " " << model << std::endl;
}

// Copy constructor
Car::Car(const Car& other) 
    : Vehicle(other), 
      _engine(other._engine), 
      _currentSpeed(other._currentSpeed),
      _maxSpeed(other._maxSpeed) {
    std::cout << "[Car] Copy constructor" << std::endl;
}

// Copy assignment operator
Car& Car::operator=(const Car& other) {
    std::cout << "[Car] Copy assignment operator" << std::endl;
    if (this != &other) {
        Vehicle::operator=(other);
        _engine = other._engine;
        _currentSpeed = other._currentSpeed;
        _maxSpeed = other._maxSpeed;
    }
    return *this;
}

// Destructor
Car::~Car() {
    std::cout << "[Car] Destructor" << std::endl;
}

// Start car
void Car::start() {
    std::cout << "Starting " << _brand << " " << _model << "..." << std::endl;
    _engine.startEngine();
    _isRunning = true;
}

// Stop car
void Car::stop() {
    std::cout << "Stopping " << _brand << " " << _model << "..." << std::endl;
    _currentSpeed = 0;
    _engine.stopEngine();
    _isRunning = false;
}

// Accelerate
void Car::accelerate(int speed) {
    if (_isRunning) {
        _currentSpeed += speed;
        if (_currentSpeed > _maxSpeed) {
            _currentSpeed = _maxSpeed;
        }
        std::cout << "Accelerating... Current speed: " << _currentSpeed << " km/h" << std::endl;
    } else {
        std::cout << "Cannot accelerate: Car is not running" << std::endl;
    }
}

// Brake
void Car::brake(int speed) {
    _currentSpeed -= speed;
    if (_currentSpeed < 0) {
        _currentSpeed = 0;
    }
    std::cout << "Braking... Current speed: " << _currentSpeed << " km/h" << std::endl;
}

// Function overloading: setSpeed(int)
void Car::setSpeed(int speed) {
    _currentSpeed = speed;
    std::cout << "Speed set to: " << _currentSpeed << " km/h (int)" << std::endl;
}

// Function overloading: setSpeed(double)
void Car::setSpeed(double speed) {
    _currentSpeed = static_cast<int>(speed);
    std::cout << "Speed set to: " << _currentSpeed << " km/h (double)" << std::endl;
}

// Function overloading: setSpeed(int, int)
void Car::setSpeed(int speed, int maxSpeed) {
    _currentSpeed = speed;
    _maxSpeed = maxSpeed;
    std::cout << "Speed: " << _currentSpeed << "/" << _maxSpeed << " km/h (both)" << std::endl;
}

// Getters
int Car::getCurrentSpeed() const { return _currentSpeed; }
int Car::getMaxSpeed() const { return _maxSpeed; }
Engine& Car::getEngine() { return _engine; }

// Display
void Car::display() const {
    std::cout << "==============================" << std::endl;
    std::cout << "Car Information:" << std::endl;
    std::cout << "   Brand: " << _brand << std::endl;
    std::cout << "   Model: " << _model << std::endl;
    std::cout << "   Year: " << _year << std::endl;
    std::cout << "   Engine: " << _engine.getType() << " (" << _engine.getHorsepower() << " HP)" << std::endl;
    std::cout << "   Speed: " << _currentSpeed << "/" << _maxSpeed << " km/h" << std::endl;
    std::cout << "   Status: " << (_isRunning ? "Running" : "Stopped") << std::endl;
    std::cout << "==============================" << std::endl;
}

// Custom honk
void Car::honk() const {
    std::cout << _brand << " " << _model << ": BEEP BEEP!" << std::endl;
}

