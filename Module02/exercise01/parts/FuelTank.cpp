/**
 * @file FuelTank.cpp
 * @brief FuelTank class implementation
 */

#include "FuelTank.hpp"
#include <sstream>
#include <iomanip>

// Default constructor
FuelTank::FuelTank()
    : _name("Unknown Fuel Tank"),
      _manufacturer("Unknown"),
      _weight(0.0),
      _capacityLiters(0.0),
      _material("Unknown"),
      _fuelType("Unknown"),
      _fuelConsumptionRate(0.0),
      _currentFuelLiters(0.0),
      _fuelTemperature(20.0),
      _capClosed(true) {
    std::cout << "[FuelTank] Default constructor" << std::endl;
}

// Parameterized constructor
FuelTank::FuelTank(std::string name, std::string manufacturer, double weight,
                   double capacityLiters, std::string material, std::string fuelType,
                   double fuelConsumptionRate)
    : _name(name),
      _manufacturer(manufacturer),
      _weight(weight),
      _capacityLiters(capacityLiters),
      _material(material),
      _fuelType(fuelType),
      _fuelConsumptionRate(fuelConsumptionRate),
      _currentFuelLiters(capacityLiters * 0.5),  // Start with half tank
      _fuelTemperature(20.0),
      _capClosed(true) {
    std::cout << "[FuelTank] Parameterized constructor: " << _capacityLiters 
              << "L capacity" << std::endl;
}

// Copy constructor
FuelTank::FuelTank(const FuelTank& other)
    : _name(other._name),
      _manufacturer(other._manufacturer),
      _weight(other._weight),
      _capacityLiters(other._capacityLiters),
      _material(other._material),
      _fuelType(other._fuelType),
      _fuelConsumptionRate(other._fuelConsumptionRate),
      _currentFuelLiters(other._currentFuelLiters),
      _fuelTemperature(other._fuelTemperature),
      _capClosed(other._capClosed) {
    std::cout << "[FuelTank] Copy constructor" << std::endl;
}

// Copy assignment operator
FuelTank& FuelTank::operator=(const FuelTank& other) {
    std::cout << "[FuelTank] Copy assignment operator" << std::endl;
    if (this != &other) {
        _name = other._name;
        _manufacturer = other._manufacturer;
        _weight = other._weight;
        _capacityLiters = other._capacityLiters;
        _material = other._material;
        _fuelType = other._fuelType;
        _fuelConsumptionRate = other._fuelConsumptionRate;
        _currentFuelLiters = other._currentFuelLiters;
        _fuelTemperature = other._fuelTemperature;
        _capClosed = other._capClosed;
    }
    return *this;
}

// Destructor
FuelTank::~FuelTank() {
    std::cout << "[FuelTank] Destructor" << std::endl;
}

// IPart interface implementation
void FuelTank::print() const {
    std::cout << "┌─────────────────────────────────────────┐" << std::endl;
    std::cout << "│           FUEL TANK                     │" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Capacity: " << std::fixed << std::setprecision(1) 
              << _capacityLiters << " liters" << std::endl;
    std::cout << "│ Material: " << _material << std::endl;
    std::cout << "│ Fuel Type: " << _fuelType << std::endl;
    std::cout << "│ Consumption: " << _fuelConsumptionRate << " L/100km" << std::endl;
    std::cout << "│ Manufacturer: " << _manufacturer << std::endl;
    std::cout << "│ Weight (empty): " << _weight << " kg" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Current Fuel: " << _currentFuelLiters << " L ("
              << std::setprecision(0) << getFuelPercentage() << "%)" << std::endl;
    std::cout << "│ Estimated Range: " << std::setprecision(0) 
              << getRange() << " km" << std::endl;
    std::cout << "│ Fuel Temperature: " << std::setprecision(1) 
              << _fuelTemperature << "°C" << std::endl;
    std::cout << "│ Cap Status: " << (_capClosed ? "CLOSED" : "OPEN") << std::endl;
    std::cout << "└─────────────────────────────────────────┘" << std::endl;
}

std::string FuelTank::getInfo() const {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(1) << _capacityLiters 
       << "L " << _material << " tank (" << _fuelType << ")";
    return ss.str();
}

std::string FuelTank::getName() const {
    return _name;
}

std::string FuelTank::getManufacturer() const {
    return _manufacturer;
}

double FuelTank::getWeight() const {
    // Return weight including fuel (fuel density ~0.75 kg/L)
    return _weight + (_currentFuelLiters * 0.75);
}

void FuelTank::inspect() const {
    std::cout << "[Fuel Tank Inspection]" << std::endl;
    std::cout << "  [OK] Capacity: " << std::fixed << std::setprecision(1) 
              << _capacityLiters << " liters" << std::endl;
    std::cout << "  [OK] Material: " << _material << std::endl;
    std::cout << "  [OK] Fuel Type: " << _fuelType << std::endl;
    std::cout << "  [OK] Current Fuel: " << _currentFuelLiters << " L ("
              << std::setprecision(0) << getFuelPercentage() << "%)" << std::endl;
    
    if (getFuelPercentage() < 10.0) {
        std::cout << "  [WARNING]  FUEL LOW! Refuel soon!" << std::endl;
    } else if (getFuelPercentage() < 25.0) {
        std::cout << "  [WARNING]  Fuel getting low. Consider refueling." << std::endl;
    } else {
        std::cout << "  [OK] Fuel level is good" << std::endl;
    }
    
    std::cout << "  [OK] Estimated Range: " << std::setprecision(0) 
              << getRange() << " km" << std::endl;
    std::cout << "  [OK] Cap Status: " << (_capClosed ? "CLOSED" : "OPEN") << std::endl;
    std::cout << "  -> Fuel tank condition: EXCELLENT" << std::endl;
}

// FuelTank-specific methods
void FuelTank::refuel(double liters) {
    if (!_capClosed) {
        if (liters <= 0) {
            std::cout << "[WARNING]  Invalid fuel amount!" << std::endl;
            return;
        }
        
        double spaceAvailable = _capacityLiters - _currentFuelLiters;
        double actualRefuel = (liters > spaceAvailable) ? spaceAvailable : liters;
        
        _currentFuelLiters += actualRefuel;
        
        std::cout << "[REFUEL] Refueling... Added " << std::fixed << std::setprecision(1) 
                  << actualRefuel << " liters" << std::endl;
        std::cout << "   Current fuel: " << _currentFuelLiters << " L ("
                  << std::setprecision(0) << getFuelPercentage() << "%)" << std::endl;
        
        if (actualRefuel < liters) {
            std::cout << "   ℹ️  Tank is full! Could not add " 
                      << (liters - actualRefuel) << " L" << std::endl;
        }
    } else {
        std::cout << "[WARNING]  Cannot refuel: Fuel cap is closed! Open it first." << std::endl;
    }
}

void FuelTank::consumeFuel(double liters) {
    if (liters <= 0) return;
    
    _currentFuelLiters -= liters;
    if (_currentFuelLiters < 0) _currentFuelLiters = 0;
    
    if (_currentFuelLiters == 0) {
        std::cout << "[WARNING]  FUEL EMPTY! Refuel immediately!" << std::endl;
    } else if (getFuelPercentage() < 10.0) {
        std::cout << "[WARNING]  FUEL LOW (" << std::fixed << std::setprecision(0) 
                  << getFuelPercentage() << "%)!" << std::endl;
    }
}

void FuelTank::openCap() {
    if (_capClosed) {
        _capClosed = false;
        std::cout << "[UNLOCK] Fuel cap opened" << std::endl;
    } else {
        std::cout << "[WARNING]  Fuel cap is already open!" << std::endl;
    }
}

void FuelTank::closeCap() {
    if (!_capClosed) {
        _capClosed = true;
        std::cout << "[LOCK] Fuel cap closed" << std::endl;
    } else {
        std::cout << "[WARNING]  Fuel cap is already closed!" << std::endl;
    }
}

double FuelTank::getFuelPercentage() const {
    return (_currentFuelLiters / _capacityLiters) * 100.0;
}

double FuelTank::getRange() const {
    // Calculate estimated range based on current fuel and consumption rate
    return (_currentFuelLiters / _fuelConsumptionRate) * 100.0;
}

// Getters
double FuelTank::getCurrentFuel() const {
    return _currentFuelLiters;
}

double FuelTank::getCapacity() const {
    return _capacityLiters;
}

bool FuelTank::isEmpty() const {
    return _currentFuelLiters <= 0.0;
}

bool FuelTank::isFull() const {
    return _currentFuelLiters >= _capacityLiters;
}

bool FuelTank::isCapClosed() const {
    return _capClosed;
}

