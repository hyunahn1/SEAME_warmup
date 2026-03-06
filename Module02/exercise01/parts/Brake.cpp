/**
 * @file Brake.cpp
 * @brief Brake class implementation
 */

#include "Brake.hpp"
#include <sstream>
#include <iomanip>

// Default constructor
Brake::Brake()
    : _name("Unknown Brake"),
      _manufacturer("Unknown"),
      _weight(0.0),
      _type("Unknown"),
      _position("Unknown"),
      _discDiameter(0),
      _discThickness(0),
      _discMaterial("Unknown"),
      _pistonCount(0),
      _caliperType("Unknown"),
      _caliperColor("Unknown"),
      _padThickness(15.0),
      _discWear(0.0),
      _temperature(20.0),
      _isEngaged(false) {
    std::cout << "[Brake] Default constructor" << std::endl;
}

// Parameterized constructor
Brake::Brake(std::string name, std::string manufacturer, double weight,
             std::string type, std::string position, int discDiameter, int discThickness,
             std::string discMaterial, int pistonCount, std::string caliperType,
             std::string caliperColor)
    : _name(name),
      _manufacturer(manufacturer),
      _weight(weight),
      _type(type),
      _position(position),
      _discDiameter(discDiameter),
      _discThickness(discThickness),
      _discMaterial(discMaterial),
      _pistonCount(pistonCount),
      _caliperType(caliperType),
      _caliperColor(caliperColor),
      _padThickness(15.0),
      _discWear(0.0),
      _temperature(20.0),
      _isEngaged(false) {
    std::cout << "[Brake] Parameterized constructor: " << _position << std::endl;
}

// Copy constructor
Brake::Brake(const Brake& other)
    : _name(other._name),
      _manufacturer(other._manufacturer),
      _weight(other._weight),
      _type(other._type),
      _position(other._position),
      _discDiameter(other._discDiameter),
      _discThickness(other._discThickness),
      _discMaterial(other._discMaterial),
      _pistonCount(other._pistonCount),
      _caliperType(other._caliperType),
      _caliperColor(other._caliperColor),
      _padThickness(other._padThickness),
      _discWear(other._discWear),
      _temperature(other._temperature),
      _isEngaged(other._isEngaged) {
    std::cout << "[Brake] Copy constructor" << std::endl;
}

// Copy assignment operator
Brake& Brake::operator=(const Brake& other) {
    std::cout << "[Brake] Copy assignment operator" << std::endl;
    if (this != &other) {
        _name = other._name;
        _manufacturer = other._manufacturer;
        _weight = other._weight;
        _type = other._type;
        _position = other._position;
        _discDiameter = other._discDiameter;
        _discThickness = other._discThickness;
        _discMaterial = other._discMaterial;
        _pistonCount = other._pistonCount;
        _caliperType = other._caliperType;
        _caliperColor = other._caliperColor;
        _padThickness = other._padThickness;
        _discWear = other._discWear;
        _temperature = other._temperature;
        _isEngaged = other._isEngaged;
    }
    return *this;
}

// Destructor
Brake::~Brake() {
    std::cout << "[Brake] Destructor: " << _position << std::endl;
}

// IPart interface implementation
void Brake::print() const {
    std::cout << "┌─────────────────────────────────────────┐" << std::endl;
    std::cout << "│              BRAKE                      │" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Position: " << std::setw(29) << std::left << _position << "│" << std::endl;
    std::cout << "│ Type: " << _type << std::endl;
    std::cout << "│ Disc: " << _discDiameter << "mm x " << _discThickness << "mm" << std::endl;
    std::cout << "│ Material: " << _discMaterial << std::endl;
    std::cout << "│ Caliper: " << _pistonCount << "-piston " << _caliperType << std::endl;
    std::cout << "│ Color: " << _caliperColor << std::endl;
    std::cout << "│ Manufacturer: " << _manufacturer << std::endl;
    std::cout << "│ Weight: " << _weight << " kg" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Pad Thickness: " << std::fixed << std::setprecision(1) 
              << _padThickness << " mm" << std::endl;
    std::cout << "│ Disc Wear: " << _discWear << " mm" << std::endl;
    std::cout << "│ Temperature: " << _temperature << "°C" << std::endl;
    std::cout << "│ Status: " << (_isEngaged ? "ENGAGED" : "Released") << std::endl;
    std::cout << "└─────────────────────────────────────────┘" << std::endl;
}

std::string Brake::getInfo() const {
    std::stringstream ss;
    ss << _type << " " << _discDiameter << "mm disc, " 
       << _pistonCount << "-piston " << _caliperColor << " caliper";
    return ss.str();
}

std::string Brake::getName() const {
    return _name;
}

std::string Brake::getManufacturer() const {
    return _manufacturer;
}

double Brake::getWeight() const {
    return _weight;
}

void Brake::inspect() const {
    std::cout << "[Brake Inspection - " << _position << "]" << std::endl;
    std::cout << "  [OK] Type: " << _type << std::endl;
    std::cout << "  [OK] Disc: " << _discDiameter << "mm x " << _discThickness 
              << "mm " << _discMaterial << std::endl;
    std::cout << "  [OK] Caliper: " << _pistonCount << "-piston " << _caliperType 
              << " (" << _caliperColor << ")" << std::endl;
    std::cout << "  [OK] Pad Thickness: " << std::fixed << std::setprecision(1) 
              << _padThickness << " mm";
    if (_padThickness >= 10.0) {
        std::cout << " (GOOD)" << std::endl;
    } else if (_padThickness >= 5.0) {
        std::cout << " (REPLACE SOON)" << std::endl;
    } else {
        std::cout << " (CRITICAL - REPLACE NOW)" << std::endl;
    }
    std::cout << "  [OK] Disc Wear: " << _discWear << " mm";
    if (_discWear <= 2.0) {
        std::cout << " (GOOD)" << std::endl;
    } else {
        std::cout << " (REPLACE SOON)" << std::endl;
    }
    std::cout << "  [OK] Temperature: " << _temperature << "°C" << std::endl;
    std::cout << "  -> Brake condition: " 
              << (_padThickness >= 10.0 && _discWear <= 2.0 ? "EXCELLENT" : "FAIR") 
              << std::endl;
}

// Brake-specific methods
void Brake::apply(int pressure) {
    if (pressure < 0) pressure = 0;
    if (pressure > 100) pressure = 100;
    
    _isEngaged = (pressure > 0);
    
    if (_isEngaged) {
        // Temperature increases with brake pressure
        _temperature += (pressure / 10.0) * 15.0;
        if (_temperature > 800.0) _temperature = 800.0;  // Max temp for carbon-ceramic
        
        std::cout << "[BRAKE] Applying " << _position << " brake at " 
                  << pressure << "% pressure" << std::endl;
        std::cout << "   Temperature: " << std::fixed << std::setprecision(1) 
                  << _temperature << "°C" << std::endl;
        
        // Simulate pad wear
        _padThickness -= 0.001 * (pressure / 100.0);
        if (_padThickness < 0) _padThickness = 0;
    }
}

void Brake::release() {
    if (_isEngaged) {
        _isEngaged = false;
        std::cout << "   " << _position << " brake released" << std::endl;
    }
}

void Brake::checkPads() {
    std::cout << "[INSPECT] Checking brake pads on " << _position << "..." << std::endl;
    std::cout << "   Pad thickness: " << std::fixed << std::setprecision(1) 
              << _padThickness << " mm" << std::endl;
    
    if (_padThickness < 3.0) {
        std::cout << "   [ERROR] CRITICAL! Replace pads immediately!" << std::endl;
    } else if (_padThickness < 5.0) {
        std::cout << "   [WARNING]  Pads are worn. Replace soon." << std::endl;
    } else if (_padThickness < 10.0) {
        std::cout << "   [WARNING]  Pads are getting thin. Monitor closely." << std::endl;
    } else {
        std::cout << "   [OK] Pads are in good condition!" << std::endl;
    }
}

void Brake::checkDisc() {
    std::cout << "[INSPECT] Checking brake disc on " << _position << "..." << std::endl;
    std::cout << "   Disc wear: " << std::fixed << std::setprecision(2) 
              << _discWear << " mm" << std::endl;
    
    if (_discWear > 3.0) {
        std::cout << "   [ERROR] Disc is worn beyond limits! Replace now!" << std::endl;
    } else if (_discWear > 2.0) {
        std::cout << "   [WARNING]  Disc wear is significant. Replace soon." << std::endl;
    } else {
        std::cout << "   [OK] Disc is in good condition!" << std::endl;
    }
}

void Brake::coolDown() {
    if (_temperature > 20.0) {
        double coolingRate = (_temperature - 20.0) * 0.1;
        _temperature -= coolingRate;
        if (_temperature < 20.0) _temperature = 20.0;
        
        std::cout << "[COOL]  " << _position << " brake cooling down... " 
                  << std::fixed << std::setprecision(1) 
                  << _temperature << "°C" << std::endl;
    }
}

// Getters
std::string Brake::getPosition() const {
    return _position;
}

double Brake::getPadThickness() const {
    return _padThickness;
}

double Brake::getTemperature() const {
    return _temperature;
}

bool Brake::isEngaged() const {
    return _isEngaged;
}

