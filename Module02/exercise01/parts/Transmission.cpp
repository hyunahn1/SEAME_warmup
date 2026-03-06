/**
 * @file Transmission.cpp
 * @brief Transmission class implementation
 */

#include "Transmission.hpp"
#include <sstream>
#include <iomanip>

// Default constructor
Transmission::Transmission()
    : _name("Unknown Transmission"),
      _manufacturer("Unknown"),
      _weight(0.0),
      _type("Unknown"),
      _gearCount(0),
      _isDualClutch(false),
      _shiftTimeMs(0),
      _currentGear(0),
      _driveMode("Normal"),
      _isAutoMode(true),
      _temperature(60.0),
      _clutchWear(0.0) {
    std::cout << "[Transmission] Default constructor" << std::endl;
}

// Parameterized constructor
Transmission::Transmission(std::string name, std::string manufacturer, double weight,
                           std::string type, int gearCount, bool isDualClutch, int shiftTimeMs)
    : _name(name),
      _manufacturer(manufacturer),
      _weight(weight),
      _type(type),
      _gearCount(gearCount),
      _isDualClutch(isDualClutch),
      _shiftTimeMs(shiftTimeMs),
      _currentGear(0),
      _driveMode("Normal"),
      _isAutoMode(true),
      _temperature(60.0),
      _clutchWear(0.0) {
    std::cout << "[Transmission] Parameterized constructor: " << _type << std::endl;
}

// Copy constructor
Transmission::Transmission(const Transmission& other)
    : _name(other._name),
      _manufacturer(other._manufacturer),
      _weight(other._weight),
      _type(other._type),
      _gearCount(other._gearCount),
      _isDualClutch(other._isDualClutch),
      _shiftTimeMs(other._shiftTimeMs),
      _currentGear(other._currentGear),
      _driveMode(other._driveMode),
      _isAutoMode(other._isAutoMode),
      _temperature(other._temperature),
      _clutchWear(other._clutchWear) {
    std::cout << "[Transmission] Copy constructor" << std::endl;
}

// Copy assignment operator
Transmission& Transmission::operator=(const Transmission& other) {
    std::cout << "[Transmission] Copy assignment operator" << std::endl;
    if (this != &other) {
        _name = other._name;
        _manufacturer = other._manufacturer;
        _weight = other._weight;
        _type = other._type;
        _gearCount = other._gearCount;
        _isDualClutch = other._isDualClutch;
        _shiftTimeMs = other._shiftTimeMs;
        _currentGear = other._currentGear;
        _driveMode = other._driveMode;
        _isAutoMode = other._isAutoMode;
        _temperature = other._temperature;
        _clutchWear = other._clutchWear;
    }
    return *this;
}

// Destructor
Transmission::~Transmission() {
    std::cout << "[Transmission] Destructor: " << _type << std::endl;
}

// IPart interface implementation
void Transmission::print() const {
    std::cout << "┌─────────────────────────────────────────┐" << std::endl;
    std::cout << "│           TRANSMISSION                  │" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Type: " << std::setw(33) << std::left << _type << "│" << std::endl;
    std::cout << "│ Gears: " << _gearCount << std::endl;
    std::cout << "│ Dual-Clutch: " << (_isDualClutch ? "Yes" : "No") << std::endl;
    std::cout << "│ Shift Time: " << _shiftTimeMs << " ms" << std::endl;
    std::cout << "│ Manufacturer: " << _manufacturer << std::endl;
    std::cout << "│ Weight: " << _weight << " kg" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Current Gear: " << getGearDisplay() << std::endl;
    std::cout << "│ Drive Mode: " << _driveMode << std::endl;
    std::cout << "│ Auto Mode: " << (_isAutoMode ? "ON" : "OFF (Manual)") << std::endl;
    std::cout << "│ Temperature: " << std::fixed << std::setprecision(1) 
              << _temperature << "°C" << std::endl;
    std::cout << "│ Clutch Wear: " << _clutchWear << "%" << std::endl;
    std::cout << "└─────────────────────────────────────────┘" << std::endl;
}

std::string Transmission::getInfo() const {
    std::stringstream ss;
    ss << _type << " (" << _gearCount << " gears, " 
       << _shiftTimeMs << "ms shift time)";
    return ss.str();
}

std::string Transmission::getName() const {
    return _name;
}

std::string Transmission::getManufacturer() const {
    return _manufacturer;
}

double Transmission::getWeight() const {
    return _weight;
}

void Transmission::inspect() const {
    std::cout << "[Transmission Inspection]" << std::endl;
    std::cout << "  [OK] Type: " << _type << std::endl;
    std::cout << "  [OK] Gear Count: " << _gearCount << std::endl;
    std::cout << "  [OK] Dual-Clutch: " << (_isDualClutch ? "Yes" : "No") << std::endl;
    std::cout << "  [OK] Shift Time: " << _shiftTimeMs << " ms" << std::endl;
    std::cout << "  [OK] Current Gear: " << getGearDisplay() << std::endl;
    std::cout << "  [OK] Drive Mode: " << _driveMode << std::endl;
    std::cout << "  [OK] Temperature: " << std::fixed << std::setprecision(1) 
              << _temperature << "°C";
    if (_temperature <= 120.0) {
        std::cout << " (NORMAL)" << std::endl;
    } else {
        std::cout << " (HIGH)" << std::endl;
    }
    std::cout << "  [OK] Clutch Wear: " << _clutchWear << "%";
    if (_clutchWear < 50.0) {
        std::cout << " (GOOD)" << std::endl;
    } else if (_clutchWear < 80.0) {
        std::cout << " (FAIR)" << std::endl;
    } else {
        std::cout << " (REPLACE SOON)" << std::endl;
    }
    std::cout << "  -> Transmission condition: " 
              << (_clutchWear < 50.0 ? "EXCELLENT" : "FAIR") << std::endl;
}

// Transmission-specific methods
void Transmission::shiftUp() {
    if (_currentGear < _gearCount) {
        _currentGear++;
        _temperature += 2.0;
        _clutchWear += 0.01;
        
        std::cout << "[UP]  Shifting UP to " << getGearDisplay() 
                  << " (" << _shiftTimeMs << "ms)" << std::endl;
    } else {
        std::cout << "[WARNING]  Already in highest gear!" << std::endl;
    }
}

void Transmission::shiftDown() {
    if (_currentGear > 1) {
        _currentGear--;
        _temperature += 2.0;
        _clutchWear += 0.01;
        
        std::cout << "[DOWN]  Shifting DOWN to " << getGearDisplay() 
                  << " (" << _shiftTimeMs << "ms)" << std::endl;
    } else if (_currentGear == 0) {
        std::cout << "[WARNING]  Currently in Neutral!" << std::endl;
    } else {
        std::cout << "[WARNING]  Already in first gear!" << std::endl;
    }
}

void Transmission::shiftToGear(int gear) {
    if (gear == -1) {
        _currentGear = -1;
        std::cout << "[ROTATE] Shifted to REVERSE" << std::endl;
    } else if (gear == 0) {
        _currentGear = 0;
        std::cout << "[ROTATE] Shifted to NEUTRAL" << std::endl;
    } else if (gear >= 1 && gear <= _gearCount) {
        _currentGear = gear;
        _temperature += 2.0;
        _clutchWear += 0.01;
        std::cout << "[ROTATE] Shifted to gear " << gear << std::endl;
    } else {
        std::cout << "[WARNING]  Invalid gear: " << gear << std::endl;
    }
}

void Transmission::setDriveMode(std::string mode) {
    if (mode == "Normal" || mode == "Sport" || mode == "Sport Plus") {
        _driveMode = mode;
        std::cout << "[MODE] Drive mode set to: " << _driveMode << std::endl;
        
        if (mode == "Sport Plus") {
            std::cout << "   -> Maximum performance! Aggressive shifts!" << std::endl;
        } else if (mode == "Sport") {
            std::cout << "   -> Sporty driving with quick shifts!" << std::endl;
        } else {
            std::cout << "   -> Comfort mode for daily driving" << std::endl;
        }
    } else {
        std::cout << "[WARNING]  Invalid drive mode: " << mode << std::endl;
    }
}

void Transmission::toggleAutoMode() {
    _isAutoMode = !_isAutoMode;
    std::cout << "[ROTATE] Auto mode: " << (_isAutoMode ? "ON" : "OFF (Manual control)") 
              << std::endl;
}

void Transmission::engage() {
    if (_currentGear == 0) {
        _currentGear = 1;
        std::cout << "[OK] Transmission engaged in gear 1" << std::endl;
    } else {
        std::cout << "[WARNING]  Transmission already engaged in gear " << _currentGear << std::endl;
    }
}

void Transmission::disengage() {
    if (_currentGear != 0) {
        _currentGear = 0;
        std::cout << "[OK] Transmission disengaged (Neutral)" << std::endl;
    } else {
        std::cout << "[WARNING]  Transmission already in Neutral" << std::endl;
    }
}

// Getters
int Transmission::getCurrentGear() const {
    return _currentGear;
}

std::string Transmission::getDriveMode() const {
    return _driveMode;
}

bool Transmission::isAutoMode() const {
    return _isAutoMode;
}

double Transmission::getTemperature() const {
    return _temperature;
}

std::string Transmission::getGearDisplay() const {
    if (_currentGear == -1) return "R (Reverse)";
    if (_currentGear == 0) return "N (Neutral)";
    return std::to_string(_currentGear);
}

