/**
 * @file Engine.cpp
 * @brief Engine class implementation
 */

#include "Engine.hpp"
#include <sstream>
#include <iomanip>

// Default constructor
Engine::Engine()
    : _name("Unknown Engine"),
      _manufacturer("Unknown"),
      _weight(0.0),
      _engineType("Unknown"),
      _horsepower(0),
      _maxRPM(0),
      _displacement(0.0),
      _torque(0),
      _torqueRPM(0),
      _fuelType("Unknown"),
      _cylinders(0),
      _aspiration("Unknown"),
      _isRunning(false),
      _currentRPM(0),
      _temperature(20.0) {
    std::cout << "[Engine] Default constructor" << std::endl;
}

// Parameterized constructor
Engine::Engine(std::string name, std::string manufacturer, double weight,
               std::string engineType, int horsepower, int maxRPM,
               double displacement, int torque, int torqueRPM,
               std::string fuelType, int cylinders, std::string aspiration)
    : _name(name),
      _manufacturer(manufacturer),
      _weight(weight),
      _engineType(engineType),
      _horsepower(horsepower),
      _maxRPM(maxRPM),
      _displacement(displacement),
      _torque(torque),
      _torqueRPM(torqueRPM),
      _fuelType(fuelType),
      _cylinders(cylinders),
      _aspiration(aspiration),
      _isRunning(false),
      _currentRPM(0),
      _temperature(20.0) {
    std::cout << "[Engine] Parameterized constructor: " << _name << std::endl;
}

// Copy constructor
Engine::Engine(const Engine& other)
    : _name(other._name),
      _manufacturer(other._manufacturer),
      _weight(other._weight),
      _engineType(other._engineType),
      _horsepower(other._horsepower),
      _maxRPM(other._maxRPM),
      _displacement(other._displacement),
      _torque(other._torque),
      _torqueRPM(other._torqueRPM),
      _fuelType(other._fuelType),
      _cylinders(other._cylinders),
      _aspiration(other._aspiration),
      _isRunning(other._isRunning),
      _currentRPM(other._currentRPM),
      _temperature(other._temperature) {
    std::cout << "[Engine] Copy constructor" << std::endl;
}

// Copy assignment operator
Engine& Engine::operator=(const Engine& other) {
    std::cout << "[Engine] Copy assignment operator" << std::endl;
    if (this != &other) {
        _name = other._name;
        _manufacturer = other._manufacturer;
        _weight = other._weight;
        _engineType = other._engineType;
        _horsepower = other._horsepower;
        _maxRPM = other._maxRPM;
        _displacement = other._displacement;
        _torque = other._torque;
        _torqueRPM = other._torqueRPM;
        _fuelType = other._fuelType;
        _cylinders = other._cylinders;
        _aspiration = other._aspiration;
        _isRunning = other._isRunning;
        _currentRPM = other._currentRPM;
        _temperature = other._temperature;
    }
    return *this;
}

// Destructor
Engine::~Engine() {
    std::cout << "[Engine] Destructor: " << _name << std::endl;
}

// IPart interface implementation
void Engine::print() const {
    std::cout << "┌─────────────────────────────────────────┐" << std::endl;
    std::cout << "│              ENGINE                     │" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Name: " << std::setw(33) << std::left << _name << "│" << std::endl;
    std::cout << "│ Type: " << std::setw(33) << std::left << _engineType << "│" << std::endl;
    std::cout << "│ Power: " << _horsepower << " HP @ " << _maxRPM << " RPM" << std::endl;
    std::cout << "│ Torque: " << _torque << " Nm @ " << _torqueRPM << " RPM" << std::endl;
    std::cout << "│ Displacement: " << _displacement << "L" << std::endl;
    std::cout << "│ Cylinders: " << _cylinders << std::endl;
    std::cout << "│ Aspiration: " << _aspiration << std::endl;
    std::cout << "│ Fuel: " << _fuelType << std::endl;
    std::cout << "│ Weight: " << _weight << " kg" << std::endl;
    std::cout << "│ Manufacturer: " << _manufacturer << std::endl;
    std::cout << "│ Status: " << (_isRunning ? "Running" : "Stopped") << std::endl;
    if (_isRunning) {
        std::cout << "│ Current RPM: " << _currentRPM << std::endl;
        std::cout << "│ Temperature: " << std::fixed << std::setprecision(1) 
                  << _temperature << "°C" << std::endl;
    }
    std::cout << "└─────────────────────────────────────────┘" << std::endl;
}

std::string Engine::getInfo() const {
    std::stringstream ss;
    ss << _engineType << " (" << _horsepower << " HP, " 
       << _displacement << "L, " << _cylinders << " cylinders)";
    return ss.str();
}

std::string Engine::getName() const {
    return _name;
}

std::string Engine::getManufacturer() const {
    return _manufacturer;
}

double Engine::getWeight() const {
    return _weight;
}

void Engine::inspect() const {
    std::cout << "[Engine Inspection]" << std::endl;
    std::cout << "  [OK] Engine Type: " << _engineType << std::endl;
    std::cout << "  [OK] Displacement: " << _displacement << "L" << std::endl;
    std::cout << "  [OK] Power Output: " << _horsepower << " HP @ " << _maxRPM << " RPM" << std::endl;
    std::cout << "  [OK] Torque: " << _torque << " Nm @ " << _torqueRPM << " RPM" << std::endl;
    std::cout << "  [OK] Aspiration: " << _aspiration << std::endl;
    std::cout << "  [OK] Fuel Type: " << _fuelType << std::endl;
    std::cout << "  [OK] Current Temperature: " << std::fixed << std::setprecision(1) 
              << _temperature << "°C" << std::endl;
    std::cout << "  [OK] Status: " << (_isRunning ? "Running" : "Stopped") << std::endl;
    std::cout << "  -> Engine condition: EXCELLENT" << std::endl;
}

// Engine-specific methods
void Engine::start() {
    if (!_isRunning) {
        std::cout << "[ENGINE] Starting " << _engineType << " engine..." << std::endl;
        std::cout << "         VROOM! Engine started!" << std::endl;
        _isRunning = true;
        _currentRPM = 1000;  // Idle RPM
        _temperature = 90.0;  // Operating temperature
    } else {
        std::cout << "[WARNING] Engine is already running!" << std::endl;
    }
}

void Engine::stop() {
    if (_isRunning) {
        std::cout << "[ENGINE] Stopping engine..." << std::endl;
        _isRunning = false;
        _currentRPM = 0;
        _temperature = 20.0;  // Cool down
        std::cout << "         Engine stopped." << std::endl;
    } else {
        std::cout << "[WARNING] Engine is already stopped!" << std::endl;
    }
}

void Engine::rev(int targetRPM) {
    if (!_isRunning) {
        std::cout << "[WARNING] Cannot rev: Engine is not running!" << std::endl;
        return;
    }
    
    if (targetRPM > _maxRPM) {
        std::cout << "[WARNING] Cannot exceed max RPM (" << _maxRPM << ")!" << std::endl;
        targetRPM = _maxRPM;
    }
    
    _currentRPM = targetRPM;
    _temperature += (targetRPM / 1000.0) * 2;  // Temperature increases with RPM
    
    std::cout << "[REV] REVVING! RPM: " << _currentRPM << " / " << _maxRPM 
              << " | Temp: " << std::fixed << std::setprecision(1) 
              << _temperature << "°C" << std::endl;
}

void Engine::idle() {
    if (_isRunning) {
        _currentRPM = 1000;
        std::cout << "         Engine idling at " << _currentRPM << " RPM" << std::endl;
    }
}

// Getters
int Engine::getHorsepower() const {
    return _horsepower;
}

int Engine::getCurrentRPM() const {
    return _currentRPM;
}

double Engine::getTemperature() const {
    return _temperature;
}

bool Engine::isRunning() const {
    return _isRunning;
}

std::string Engine::getEngineType() const {
    return _engineType;
}

double Engine::getDisplacement() const {
    return _displacement;
}

