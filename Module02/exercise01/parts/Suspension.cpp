/**
 * @file Suspension.cpp
 * @brief Suspension class implementation
 */

#include "Suspension.hpp"
#include <sstream>
#include <iomanip>

// Default constructor
Suspension::Suspension()
    : _name("Unknown Suspension"),
      _manufacturer("Unknown"),
      _weight(0.0),
      _type("Unknown"),
      _frontType("Unknown"),
      _rearType("Unknown"),
      _isAdjustable(false),
      _rideHeightMm(0),
      _normalRideHeight(0),
      _minRideHeight(0),
      _mode("Normal"),
      _damperStiffness(5),
      _compressionRate(50.0),
      _reboundRate(50.0) {
    std::cout << "[Suspension] Default constructor" << std::endl;
}

// Parameterized constructor
Suspension::Suspension(std::string name, std::string manufacturer, double weight,
                       std::string type, std::string frontType, std::string rearType,
                       bool isAdjustable, int normalRideHeight, int minRideHeight)
    : _name(name),
      _manufacturer(manufacturer),
      _weight(weight),
      _type(type),
      _frontType(frontType),
      _rearType(rearType),
      _isAdjustable(isAdjustable),
      _rideHeightMm(normalRideHeight),
      _normalRideHeight(normalRideHeight),
      _minRideHeight(minRideHeight),
      _mode("Normal"),
      _damperStiffness(5),
      _compressionRate(50.0),
      _reboundRate(50.0) {
    std::cout << "[Suspension] Parameterized constructor: " << _type << std::endl;
}

// Copy constructor
Suspension::Suspension(const Suspension& other)
    : _name(other._name),
      _manufacturer(other._manufacturer),
      _weight(other._weight),
      _type(other._type),
      _frontType(other._frontType),
      _rearType(other._rearType),
      _isAdjustable(other._isAdjustable),
      _rideHeightMm(other._rideHeightMm),
      _normalRideHeight(other._normalRideHeight),
      _minRideHeight(other._minRideHeight),
      _mode(other._mode),
      _damperStiffness(other._damperStiffness),
      _compressionRate(other._compressionRate),
      _reboundRate(other._reboundRate) {
    std::cout << "[Suspension] Copy constructor" << std::endl;
}

// Copy assignment operator
Suspension& Suspension::operator=(const Suspension& other) {
    std::cout << "[Suspension] Copy assignment operator" << std::endl;
    if (this != &other) {
        _name = other._name;
        _manufacturer = other._manufacturer;
        _weight = other._weight;
        _type = other._type;
        _frontType = other._frontType;
        _rearType = other._rearType;
        _isAdjustable = other._isAdjustable;
        _rideHeightMm = other._rideHeightMm;
        _normalRideHeight = other._normalRideHeight;
        _minRideHeight = other._minRideHeight;
        _mode = other._mode;
        _damperStiffness = other._damperStiffness;
        _compressionRate = other._compressionRate;
        _reboundRate = other._reboundRate;
    }
    return *this;
}

// Destructor
Suspension::~Suspension() {
    std::cout << "[Suspension] Destructor: " << _type << std::endl;
}

// IPart interface implementation
void Suspension::print() const {
    std::cout << "┌─────────────────────────────────────────┐" << std::endl;
    std::cout << "│           SUSPENSION                    │" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Type: " << std::setw(33) << std::left << _type << "│" << std::endl;
    std::cout << "│ Front: " << _frontType << std::endl;
    std::cout << "│ Rear: " << _rearType << std::endl;
    std::cout << "│ Adjustable: " << (_isAdjustable ? "Yes" : "No") << std::endl;
    std::cout << "│ Manufacturer: " << _manufacturer << std::endl;
    std::cout << "│ Weight: " << _weight << " kg" << std::endl;
    std::cout << "├─────────────────────────────────────────┤" << std::endl;
    std::cout << "│ Mode: " << _mode << std::endl;
    std::cout << "│ Ride Height: " << _rideHeightMm << " mm" << std::endl;
    std::cout << "│ Damper Stiffness: " << _damperStiffness << "/10" << std::endl;
    std::cout << "│ Compression Rate: " << std::fixed << std::setprecision(1) 
              << _compressionRate << " mm/s" << std::endl;
    std::cout << "│ Rebound Rate: " << _reboundRate << " mm/s" << std::endl;
    std::cout << "└─────────────────────────────────────────┘" << std::endl;
}

std::string Suspension::getInfo() const {
    std::stringstream ss;
    ss << _type << " (Front: " << _frontType << ", Rear: " << _rearType << ")";
    return ss.str();
}

std::string Suspension::getName() const {
    return _name;
}

std::string Suspension::getManufacturer() const {
    return _manufacturer;
}

double Suspension::getWeight() const {
    return _weight;
}

void Suspension::inspect() const {
    std::cout << "[Suspension Inspection]" << std::endl;
    std::cout << "  [OK] Type: " << _type << std::endl;
    std::cout << "  [OK] Front: " << _frontType << std::endl;
    std::cout << "  [OK] Rear: " << _rearType << std::endl;
    std::cout << "  [OK] Adjustable: " << (_isAdjustable ? "Yes (PASM)" : "No") << std::endl;
    std::cout << "  [OK] Current Mode: " << _mode << std::endl;
    std::cout << "  [OK] Ride Height: " << _rideHeightMm << " mm";
    if (_rideHeightMm == _normalRideHeight) {
        std::cout << " (NORMAL)" << std::endl;
    } else if (_rideHeightMm == _minRideHeight) {
        std::cout << " (TRACK - LOWERED)" << std::endl;
    } else {
        std::cout << " (CUSTOM)" << std::endl;
    }
    std::cout << "  [OK] Damper Stiffness: " << _damperStiffness << "/10" << std::endl;
    std::cout << "  -> Suspension condition: EXCELLENT" << std::endl;
}

// Suspension-specific methods
void Suspension::setMode(std::string mode) {
    if (mode == "Normal" || mode == "Sport" || mode == "Track") {
        _mode = mode;
        
        if (mode == "Normal") {
            _damperStiffness = 5;
            _compressionRate = 50.0;
            _reboundRate = 50.0;
            std::cout << "[MODE] Suspension mode: NORMAL" << std::endl;
            std::cout << "   -> Comfortable ride for daily driving" << std::endl;
        } else if (mode == "Sport") {
            _damperStiffness = 7;
            _compressionRate = 70.0;
            _reboundRate = 70.0;
            std::cout << "[MODE] Suspension mode: SPORT" << std::endl;
            std::cout << "   -> Firmer damping for spirited driving" << std::endl;
        } else if (mode == "Track") {
            _damperStiffness = 10;
            _compressionRate = 100.0;
            _reboundRate = 100.0;
            lowerForTrack();
            std::cout << "[MODE] Suspension mode: TRACK" << std::endl;
            std::cout << "   -> Maximum stiffness and lowered for racing!" << std::endl;
        }
    } else {
        std::cout << "[WARNING]  Invalid suspension mode: " << mode << std::endl;
    }
}

void Suspension::adjustRideHeight(int heightMm) {
    if (heightMm < _minRideHeight) {
        std::cout << "[WARNING]  Cannot lower below minimum: " << _minRideHeight << " mm" << std::endl;
        heightMm = _minRideHeight;
    } else if (heightMm > _normalRideHeight) {
        std::cout << "[WARNING]  Cannot raise above normal: " << _normalRideHeight << " mm" << std::endl;
        heightMm = _normalRideHeight;
    }
    
    _rideHeightMm = heightMm;
    std::cout << "[MEASURE] Ride height adjusted to: " << _rideHeightMm << " mm" << std::endl;
}

void Suspension::lowerForTrack() {
    _rideHeightMm = _minRideHeight;
    std::cout << "[DOWN]  Lowering suspension for track use: " << _rideHeightMm << " mm" << std::endl;
    std::cout << "   -> Improved aerodynamics and handling!" << std::endl;
}

void Suspension::raiseToNormal() {
    _rideHeightMm = _normalRideHeight;
    std::cout << "[UP]  Raising suspension to normal height: " << _rideHeightMm << " mm" << std::endl;
}

void Suspension::adjustDamperStiffness(int stiffness) {
    if (stiffness < 1) stiffness = 1;
    if (stiffness > 10) stiffness = 10;
    
    _damperStiffness = stiffness;
    _compressionRate = stiffness * 10.0;
    _reboundRate = stiffness * 10.0;
    
    std::cout << "[ADJUST] Damper stiffness adjusted to: " << _damperStiffness << "/10" << std::endl;
    if (stiffness <= 3) {
        std::cout << "   -> Soft (Comfortable)" << std::endl;
    } else if (stiffness <= 7) {
        std::cout << "   -> Medium (Balanced)" << std::endl;
    } else {
        std::cout << "   -> Stiff (Track-focused)" << std::endl;
    }
}

// Getters
std::string Suspension::getMode() const {
    return _mode;
}

int Suspension::getRideHeight() const {
    return _rideHeightMm;
}

int Suspension::getDamperStiffness() const {
    return _damperStiffness;
}

