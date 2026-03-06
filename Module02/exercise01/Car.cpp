/**
 * @file Car.cpp
 * @brief Car class implementation - Audi R8 V10 Performance
 */

#include "Car.hpp"
#include <iomanip>

// Default constructor
Car::Car()
    : _brand("Unknown"),
      _model("Unknown"),
      _year(0),
      _color("Unknown"),
      _weight(0.0),
      _isRunning(false),
      _currentSpeed(0),
      _maxSpeed(0),
      _odometer(0.0) {
    std::cout << "[Car] Default constructor" << std::endl;
}

// Parameterized constructor - Creates a complete Audi R8!
Car::Car(std::string brand, std::string model, int year, std::string color)
    : _brand(brand),
      _model(model),
      _year(year),
      _color(color),
      _weight(1595.0),  // kg
      _isRunning(false),
      _currentSpeed(0),
      _maxSpeed(331),   // km/h
      _odometer(0.0) {
    
    std::cout << "\n╔════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║      BUILDING AUDI R8 V10 PERFORMANCE (" << year << ")   ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════╝\n" << std::endl;
    
    // Create Engine using make_unique (C++14)
    _engine = std::make_unique<Engine>(
        "5.2L V10 FSI Engine",
        "Audi",
        256.0,  // kg
        "5.2L V10 FSI",
        562,    // HP
        8700,   // Max RPM
        5.2,    // Displacement (L)
        550,    // Torque (Nm)
        6400,   // Torque RPM
        "Premium Gasoline (98 RON)",
        10,     // Cylinders
        "Naturally Aspirated"
    );
    
    // Create 4 Wheels (19" all around for R8)
    _wheels.push_back(std::make_unique<Wheel>(
        "R8 Front Left Wheel", "Audi", 13.0,
        19, 8.5, "Cast Aluminum", "Titanium Gray", "Front-Left",
        "Michelin", "Pilot Sport 4S", "245/35 ZR19", 245, 35
    ));
    _wheels.push_back(std::make_unique<Wheel>(
        "R8 Front Right Wheel", "Audi", 13.0,
        19, 8.5, "Cast Aluminum", "Titanium Gray", "Front-Right",
        "Michelin", "Pilot Sport 4S", "245/35 ZR19", 245, 35
    ));
    _wheels.push_back(std::make_unique<Wheel>(
        "R8 Rear Left Wheel", "Audi", 14.5,
        19, 11.0, "Cast Aluminum", "Titanium Gray", "Rear-Left",
        "Michelin", "Pilot Sport 4S", "305/30 ZR19", 305, 30
    ));
    _wheels.push_back(std::make_unique<Wheel>(
        "R8 Rear Right Wheel", "Audi", 14.5,
        19, 11.0, "Cast Aluminum", "Titanium Gray", "Rear-Right",
        "Michelin", "Pilot Sport 4S", "305/30 ZR19", 305, 30
    ));
    
    // Create 4 Brakes (Carbon-Ceramic)
    _brakes.push_back(std::make_unique<Brake>(
        "Carbon-Ceramic Front Left", "Audi", 9.0,
        "Carbon-Ceramic", "Front-Left", 380, 38,
        "Carbon-Ceramic Composite", 6, "Aluminum Monobloc", "Red"
    ));
    _brakes.push_back(std::make_unique<Brake>(
        "Carbon-Ceramic Front Right", "Audi", 9.0,
        "Carbon-Ceramic", "Front-Right", 380, 38,
        "Carbon-Ceramic Composite", 6, "Aluminum Monobloc", "Red"
    ));
    _brakes.push_back(std::make_unique<Brake>(
        "Carbon-Ceramic Rear Left", "Audi", 7.5,
        "Carbon-Ceramic", "Rear-Left", 356, 32,
        "Carbon-Ceramic Composite", 4, "Aluminum Monobloc", "Red"
    ));
    _brakes.push_back(std::make_unique<Brake>(
        "Carbon-Ceramic Rear Right", "Audi", 7.5,
        "Carbon-Ceramic", "Rear-Right", 356, 32,
        "Carbon-Ceramic Composite", 4, "Aluminum Monobloc", "Red"
    ));
    
    // Create Transmission (7-speed S tronic)
    _transmission = std::make_unique<Transmission>(
        "7-speed S tronic",
        "Audi",
        90.0,  // kg
        "7-speed S tronic (Dual-Clutch)",
        7,     // Gears
        true,  // Dual-clutch
        120    // Shift time (ms)
    );
    
    // Create Suspension (Audi Magnetic Ride)
    _suspension = std::make_unique<Suspension>(
        "Audi Magnetic Ride",
        "Audi",
        110.0,  // kg
        "Magnetic Ride Adaptive",
        "Double Wishbone",
        "Double Wishbone",
        true,   // Adjustable
        125,    // Normal ride height (mm)
        105     // Min ride height (mm)
    );
    
    // Create Fuel Tank
    _fuelTank = std::make_unique<FuelTank>(
        "R8 Fuel Tank",
        "Audi",
        16.0,   // kg (empty)
        73.0,   // Capacity (L)
        "Aluminum",
        "Premium Gasoline (98 RON)",
        12.6    // Consumption (L/100km)
    );
    
    std::cout << "\n[OK] Audi R8 V10 Performance assembly complete!" << std::endl;
    std::cout << "     Quattro AWD system ready!" << std::endl;
    std::cout << "     All parts installed with smart pointers (unique_ptr)" << std::endl;
    std::cout << "     Memory management: AUTOMATIC (no manual delete needed!)\n" << std::endl;
}

// Destructor (smart pointers automatically clean up!)
Car::~Car() {
    std::cout << "\n[Car] Destructor: " << _brand << " " << _model << std::endl;
    std::cout << "   Smart pointers will automatically delete all parts..." << std::endl;
    // No manual delete needed! unique_ptr handles everything! ✨
}

// Car operations
void Car::start() {
    if (!_isRunning) {
        std::cout << "\n[START] Starting " << _brand << " " << _model << "..." << std::endl;
        _engine->start();
        _transmission->engage();
        _isRunning = true;
        std::cout << "[OK] " << _brand << " " << _model << " is ready to drive!\n" << std::endl;
    } else {
        std::cout << "[WARNING] Car is already running!" << std::endl;
    }
}

void Car::stop() {
    if (_isRunning) {
        std::cout << "\n[STOP] Stopping " << _brand << " " << _model << "..." << std::endl;
        
        // Brake to stop
        while (_currentSpeed > 0) {
            brake(50);
        }
        
        _transmission->disengage();
        _engine->stop();
        _isRunning = false;
        std::cout << "[OK] " << _brand << " " << _model << " stopped.\n" << std::endl;
    } else {
        std::cout << "[WARNING] Car is already stopped!" << std::endl;
    }
}

void Car::accelerate(int targetSpeed) {
    if (!_isRunning) {
        std::cout << "[WARNING] Cannot accelerate: Car is not running!" << std::endl;
        return;
    }
    
    if (targetSpeed > _maxSpeed) {
        targetSpeed = _maxSpeed;
    }
    
    std::cout << "\n[ACCEL] ACCELERATING!" << std::endl;
    
    while (_currentSpeed < targetSpeed) {
        _currentSpeed += 20;
        if (_currentSpeed > targetSpeed) _currentSpeed = targetSpeed;
        
        // Auto shift based on speed
        if (_transmission->isAutoMode()) {
            int targetGear = (_currentSpeed / 50) + 1;
            if (targetGear > 7) targetGear = 7;
            if (targetGear != _transmission->getCurrentGear()) {
                _transmission->shiftToGear(targetGear);
            }
        }
        
        // Rev engine
        int rpm = 2000 + (_currentSpeed * 20);
        _engine->rev(rpm);
    }
    
    std::cout << "   Current speed: " << _currentSpeed << " km/h" << std::endl;
}

void Car::brake(int amount) {
    if (_currentSpeed > 0) {
        std::cout << "\n[BRAKE] BRAKING!" << std::endl;
        
        // Apply all brakes
        for (auto& brake : _brakes) {
            brake->apply(amount);
        }
        
        _currentSpeed -= amount;
        if (_currentSpeed < 0) _currentSpeed = 0;
        
        std::cout << "   Current speed: " << _currentSpeed << " km/h" << std::endl;
        
        // Release brakes
        for (auto& brake : _brakes) {
            brake->release();
        }
    }
}

void Car::drive(double distanceKm) {
    if (!_isRunning) {
        std::cout << "[WARNING] Cannot drive: Car is not running!" << std::endl;
        return;
    }
    
    std::cout << "\n[DRIVE] Driving " << distanceKm << " km..." << std::endl;
    
    // Consume fuel
    double fuelNeeded = (distanceKm / 100.0) * 13.3;  // L/100km
    _fuelTank->consumeFuel(fuelNeeded);
    
    // Update odometer
    _odometer += distanceKm;
    
    std::cout << "   Distance traveled: " << distanceKm << " km" << std::endl;
    std::cout << "   Total odometer: " << std::fixed << std::setprecision(1) 
              << _odometer << " km" << std::endl;
    std::cout << "   Fuel consumed: " << fuelNeeded << " L" << std::endl;
}

void Car::refuel(double liters) {
    std::cout << "\n[REFUEL] Refueling..." << std::endl;
    _fuelTank->openCap();
    _fuelTank->refuel(liters);
    _fuelTank->closeCap();
}

// Part management
void Car::printAllParts() const {
    std::cout << "\n╔════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║        ALL PARTS - " << _brand << " " << _model << "       ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════╝\n" << std::endl;
    
    _engine->print();
    std::cout << std::endl;
    
    for (const auto& wheel : _wheels) {
        wheel->print();
        std::cout << std::endl;
    }
    
    for (const auto& brake : _brakes) {
        brake->print();
        std::cout << std::endl;
    }
    
    _transmission->print();
    std::cout << std::endl;
    
    _suspension->print();
    std::cout << std::endl;
    
    _fuelTank->print();
    std::cout << std::endl;
}

void Car::inspectAllParts() const {
    std::cout << "\n╔════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║      FULL INSPECTION - " << _brand << " " << _model << "    ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════╝\n" << std::endl;
    
    _engine->inspect();
    std::cout << std::endl;
    
    for (const auto& wheel : _wheels) {
        wheel->inspect();
        std::cout << std::endl;
    }
    
    for (const auto& brake : _brakes) {
        brake->inspect();
        std::cout << std::endl;
    }
    
    _transmission->inspect();
    std::cout << std::endl;
    
    _suspension->inspect();
    std::cout << std::endl;
    
    _fuelTank->inspect();
    std::cout << std::endl;
    
    std::cout << "[OK] Full inspection complete! All systems nominal.\n" << std::endl;
}

void Car::printCarInfo() const {
    std::cout << "\n╔════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║           CAR INFORMATION                      ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════╝" << std::endl;
    std::cout << "  Brand: " << _brand << std::endl;
    std::cout << "  Model: " << _model << std::endl;
    std::cout << "  Year: " << _year << std::endl;
    std::cout << "  Color: " << _color << std::endl;
    std::cout << "  Weight: " << _weight << " kg" << std::endl;
    std::cout << "  Max Speed: " << _maxSpeed << " km/h" << std::endl;
    std::cout << "  Engine: " << _engine->getInfo() << std::endl;
    std::cout << "  Transmission: " << _transmission->getInfo() << std::endl;
    std::cout << "  Status: " << (_isRunning ? "Running" : "Stopped") << std::endl;
    std::cout << "  Current Speed: " << _currentSpeed << " km/h" << std::endl;
    std::cout << "  Odometer: " << std::fixed << std::setprecision(1) 
              << _odometer << " km" << std::endl;
    std::cout << "  Fuel: " << _fuelTank->getCurrentFuel() << " / " 
              << _fuelTank->getCapacity() << " L" << std::endl;
    std::cout << "════════════════════════════════════════════════\n" << std::endl;
}

// Advanced features
void Car::setDriveMode(std::string mode) {
    std::cout << "\n[MODE] Setting drive mode to: " << mode << std::endl;
    _transmission->setDriveMode(mode);
    _suspension->setMode(mode);
}

void Car::activateTrackMode() {
    std::cout << "\n[TRACK MODE] ACTIVATING TRACK MODE!" << std::endl;
    setDriveMode("Track");
    std::cout << "   → Maximum performance activated!" << std::endl;
    std::cout << "   → Suspension lowered and stiffened" << std::endl;
    std::cout << "   → Transmission in Sport Plus mode" << std::endl;
    std::cout << "   → Ready for the track!\n" << std::endl;
}

void Car::shiftGear(int gear) {
    _transmission->shiftToGear(gear);
}

// Getters
std::string Car::getBrand() const { return _brand; }
std::string Car::getModel() const { return _model; }
int Car::getYear() const { return _year; }
int Car::getCurrentSpeed() const { return _currentSpeed; }
bool Car::isRunning() const { return _isRunning; }
double Car::getOdometer() const { return _odometer; }

Engine* Car::getEngine() const { return _engine.get(); }
Transmission* Car::getTransmission() const { return _transmission.get(); }
Suspension* Car::getSuspension() const { return _suspension.get(); }
FuelTank* Car::getFuelTank() const { return _fuelTank.get(); }

