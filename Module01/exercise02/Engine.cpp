/**
 * @file Engine.cpp
 * @brief Engine class implementation
 */

#include "Engine.hpp"

// Default constructor
Engine::Engine() : _type("Unknown"), _horsepower(0), _isRunning(false) {
    std::cout << "[Engine] Default constructor" << std::endl;
}

// Parameterized constructor
Engine::Engine(std::string type, int horsepower) 
    : _type(type), _horsepower(horsepower), _isRunning(false) {
    std::cout << "[Engine] Created: " << _type << " engine with " << _horsepower << " HP" << std::endl;
}

// Copy constructor
Engine::Engine(const Engine& other) 
    : _type(other._type), _horsepower(other._horsepower), _isRunning(other._isRunning) {
    std::cout << "[Engine] Copy constructor" << std::endl;
}

// Copy assignment operator
Engine& Engine::operator=(const Engine& other) {
    std::cout << "[Engine] Copy assignment operator" << std::endl;
    if (this != &other) {
        _type = other._type;
        _horsepower = other._horsepower;
        _isRunning = other._isRunning;
    }
    return *this;
}

// Destructor
Engine::~Engine() {
    std::cout << "[Engine] Destructor: " << _type << " engine" << std::endl;
}

// Start engine
void Engine::startEngine() {
    if (!_isRunning) {
        _isRunning = true;
        std::cout << _type << " engine started! (Vroom!)" << std::endl;
    } else {
        std::cout << "Engine is already running" << std::endl;
    }
}

// Stop engine
void Engine::stopEngine() {
    if (_isRunning) {
        _isRunning = false;
        std::cout << _type << " engine stopped" << std::endl;
    } else {
        std::cout << "Engine is already off" << std::endl;
    }
}

// Rev engine
void Engine::revEngine() {
    if (_isRunning) {
        std::cout << "VROOOOM! Engine revving at " << _horsepower << " HP!" << std::endl;
    } else {
        std::cout << "Cannot rev: Engine is off" << std::endl;
    }
}

// Getters
std::string Engine::getType() const { return _type; }
int Engine::getHorsepower() const { return _horsepower; }
bool Engine::isRunning() const { return _isRunning; }

// Setters
void Engine::setType(std::string type) { _type = type; }
void Engine::setHorsepower(int horsepower) { _horsepower = horsepower; }

