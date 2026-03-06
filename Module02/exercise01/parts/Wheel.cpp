/**
 * @file Wheel.cpp
 * @brief Wheel class implementation
 */

#include "Wheel.hpp"
#include <sstream>
#include <iomanip>

// Default constructor
Wheel::Wheel()
    : _name("Unknown Wheel"),
      _manufacturer("Unknown"),
      _weight(0.0),
      _diameter(0),
      _width(0.0),
      _material("Unknown"),
      _finish("Unknown"),
      _position("Unknown"),
      _tireManufacturer("Unknown"),
      _tireModel("Unknown"),
      _tireSize("Unknown"),
      _tireWidth(0),
      _aspectRatio(0),
      _tirePressure(32.0),
      _treadDepth(8.0) {
    std::cout << "[Wheel] Default constructor" << std::endl;
}

// Parameterized constructor
Wheel::Wheel(std::string name, std::string manufacturer, double weight,
             int diameter, double width, std::string material, std::string finish,
             std::string position, std::string tireManufacturer, std::string tireModel,
             std::string tireSize, int tireWidth, int aspectRatio)
    : _name(name),
      _manufacturer(manufacturer),
      _weight(weight),
      _diameter(diameter),
      _width(width),
      _material(material),
      _finish(finish),
      _position(position),
      _tireManufacturer(tireManufacturer),
      _tireModel(tireModel),
      _tireSize(tireSize),
      _tireWidth(tireWidth),
      _aspectRatio(aspectRatio),
      _tirePressure(32.0),
      _treadDepth(8.0) {
    std::cout << "[Wheel] Parameterized constructor: " << _position << std::endl;
}

// Copy constructor
Wheel::Wheel(const Wheel& other)
    : _name(other._name),
      _manufacturer(other._manufacturer),
      _weight(other._weight),
      _diameter(other._diameter),
      _width(other._width),
      _material(other._material),
      _finish(other._finish),
      _position(other._position),
      _tireManufacturer(other._tireManufacturer),
      _tireModel(other._tireModel),
      _tireSize(other._tireSize),
      _tireWidth(other._tireWidth),
      _aspectRatio(other._aspectRatio),
      _tirePressure(other._tirePressure),
      _treadDepth(other._treadDepth) {
    std::cout << "[Wheel] Copy constructor" << std::endl;
}

// Copy assignment operator
Wheel& Wheel::operator=(const Wheel& other) {
    std::cout << "[Wheel] Copy assignment operator" << std::endl;
    if (this != &other) {
        _name = other._name;
        _manufacturer = other._manufacturer;
        _weight = other._weight;
        _diameter = other._diameter;
        _width = other._width;
        _material = other._material;
        _finish = other._finish;
        _position = other._position;
        _tireManufacturer = other._tireManufacturer;
        _tireModel = other._tireModel;
        _tireSize = other._tireSize;
        _tireWidth = other._tireWidth;
        _aspectRatio = other._aspectRatio;
        _tirePressure = other._tirePressure;
        _treadDepth = other._treadDepth;
    }
    return *this;
}

// Destructor
Wheel::~Wheel() {
    std::cout << "[Wheel] Destructor: " << _position << std::endl;
}

// IPart interface implementation
void Wheel::print() const {
    std::cout << "┌─────────────────────────────────────────┐" << std::endl;
    std::cout << "│              WHEEL                      │" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Position: " << std::setw(29) << std::left << _position << "│" << std::endl;
    std::cout << "│ Size: " << _diameter << "\" x " << std::fixed << std::setprecision(1) 
              << _width << "J" << std::endl;
    std::cout << "│ Material: " << _material << std::endl;
    std::cout << "│ Finish: " << _finish << std::endl;
    std::cout << "│ Manufacturer: " << _manufacturer << std::endl;
    std::cout << "│ Weight: " << _weight << " kg" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Tire: " << _tireManufacturer << " " << _tireModel << std::endl;
    std::cout << "│ Size: " << _tireSize << std::endl;
    std::cout << "│ Width: " << _tireWidth << " mm" << std::endl;
    std::cout << "│ Aspect Ratio: " << _aspectRatio << "%" << std::endl;
    std::cout << "│ Pressure: " << std::fixed << std::setprecision(1) 
              << _tirePressure << " PSI" << std::endl;
    std::cout << "│ Tread Depth: " << _treadDepth << " mm" << std::endl;
    std::cout << "└─────────────────────────────────────────┘" << std::endl;
}

std::string Wheel::getInfo() const {
    std::stringstream ss;
    ss << _diameter << "\" " << _material << " wheel with " 
       << _tireManufacturer << " " << _tireModel << " (" << _tireSize << ")";
    return ss.str();
}

std::string Wheel::getName() const {
    return _name;
}

std::string Wheel::getManufacturer() const {
    return _manufacturer;
}

double Wheel::getWeight() const {
    return _weight;
}

void Wheel::inspect() const {
    std::cout << "[Wheel Inspection - " << _position << "]" << std::endl;
    std::cout << "  [OK] Wheel Size: " << _diameter << "\" x " << std::fixed 
              << std::setprecision(1) << _width << "J" << std::endl;
    std::cout << "  [OK] Material: " << _material << std::endl;
    std::cout << "  [OK] Tire: " << _tireManufacturer << " " << _tireModel 
              << " (" << _tireSize << ")" << std::endl;
    std::cout << "  [OK] Tire Pressure: " << _tirePressure << " PSI";
    if (_tirePressure >= 30.0 && _tirePressure <= 35.0) {
        std::cout << " (OPTIMAL)" << std::endl;
    } else {
        std::cout << " (NEEDS ADJUSTMENT)" << std::endl;
    }
    std::cout << "  [OK] Tread Depth: " << _treadDepth << " mm";
    if (_treadDepth >= 4.0) {
        std::cout << " (GOOD)" << std::endl;
    } else {
        std::cout << " (REPLACE SOON)" << std::endl;
    }
    std::cout << "  -> Wheel condition: " 
              << (_treadDepth >= 4.0 ? "EXCELLENT" : "FAIR") << std::endl;
}

// Wheel-specific methods
void Wheel::rotate() {
    std::cout << "[ROTATE] Rotating " << _position << " wheel..." << std::endl;
}

void Wheel::checkPressure() {
    std::cout << "[CHECK] Checking tire pressure for " << _position << "..." << std::endl;
    std::cout << "   Current pressure: " << std::fixed << std::setprecision(1) 
              << _tirePressure << " PSI" << std::endl;
    
    if (_tirePressure < 30.0) {
        std::cout << "   [WARNING]  Pressure too low! Recommended: 32 PSI" << std::endl;
    } else if (_tirePressure > 35.0) {
        std::cout << "   [WARNING]  Pressure too high! Recommended: 32 PSI" << std::endl;
    } else {
        std::cout << "   [OK] Pressure is optimal!" << std::endl;
    }
}

void Wheel::inflateTire(double targetPSI) {
    std::cout << "[INFLATE] Inflating tire on " << _position << " to " 
              << std::fixed << std::setprecision(1) << targetPSI << " PSI..." << std::endl;
    _tirePressure = targetPSI;
    std::cout << "   [OK] Tire inflated successfully!" << std::endl;
}

void Wheel::checkTread() {
    std::cout << "[MEASURE] Checking tread depth for " << _position << "..." << std::endl;
    std::cout << "   Current tread depth: " << std::fixed << std::setprecision(1) 
              << _treadDepth << " mm" << std::endl;
    
    if (_treadDepth < 2.0) {
        std::cout << "   [ERROR] CRITICAL! Replace tire immediately!" << std::endl;
    } else if (_treadDepth < 4.0) {
        std::cout << "   [WARNING]  Tread is worn. Replace soon." << std::endl;
    } else {
        std::cout << "   [OK] Tread depth is good!" << std::endl;
    }
}

// Getters
int Wheel::getDiameter() const {
    return _diameter;
}

std::string Wheel::getPosition() const {
    return _position;
}

double Wheel::getTirePressure() const {
    return _tirePressure;
}

std::string Wheel::getTireInfo() const {
    std::stringstream ss;
    ss << _tireManufacturer << " " << _tireModel << " " << _tireSize;
    return ss.str();
}

