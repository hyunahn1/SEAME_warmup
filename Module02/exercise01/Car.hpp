/**
 * @file Car.hpp
 * @brief Car class header - Audi R8 V10 Performance (2024)
 * 
 * This class demonstrates:
 * - Smart pointers (unique_ptr) for automatic memory management
 * - Composition (Car HAS-A parts)
 * - Polymorphism (all parts implement IPart interface)
 * - RAII (Resource Acquisition Is Initialization)
 * 
 * Audi R8 V10 Performance (2024) Specifications:
 * - Engine: 5.2L V10 FSI, 562 HP
 * - Drivetrain: Quattro AWD
 * - 0-100 km/h: 3.1 seconds
 * - Top Speed: 331 km/h
 * - Weight: 1,595 kg
 */

#pragma once

#include "IPart.hpp"
#include "parts/Engine.hpp"
#include "parts/Wheel.hpp"
#include "parts/Brake.hpp"
#include "parts/Transmission.hpp"
#include "parts/Suspension.hpp"
#include "parts/FuelTank.hpp"
#include <memory>
#include <vector>
#include <string>
#include <iostream>

/**
 * @class Car
 * @brief Represents an Audi R8 V10 Performance with all its parts
 * 
 * Uses unique_ptr for automatic memory management (no manual delete needed!)
 * All parts are managed through the IPart interface for polymorphism.
 */
class Car {
private:
    // Car basic information
    std::string _brand;
    std::string _model;
    int _year;
    std::string _color;
    double _weight;  // kg
    
    // Smart pointers to parts (automatic memory management!)
    std::unique_ptr<Engine> _engine;
    std::vector<std::unique_ptr<Wheel>> _wheels;        // 4 wheels
    std::vector<std::unique_ptr<Brake>> _brakes;        // 4 brakes
    std::unique_ptr<Transmission> _transmission;
    std::unique_ptr<Suspension> _suspension;
    std::unique_ptr<FuelTank> _fuelTank;
    
    // Car state
    bool _isRunning;
    int _currentSpeed;  // km/h
    int _maxSpeed;      // km/h
    double _odometer;   // km
    
public:
    // Orthodox Canonical Form
    Car();
    Car(std::string brand, std::string model, int year, std::string color);
    Car(const Car& other) = delete;              // Prevent copying (unique_ptr!)
    Car& operator=(const Car& other) = delete;   // Prevent assignment (unique_ptr!)
    ~Car();
    
    // Car operations
    void start();
    void stop();
    void accelerate(int targetSpeed);
    void brake(int amount);
    void drive(double distanceKm);
    void refuel(double liters);
    
    // Part management
    void printAllParts() const;
    void inspectAllParts() const;
    void printCarInfo() const;
    
    // Advanced features
    void setDriveMode(std::string mode);  // Normal, Sport, Track
    void activateTrackMode();
    void shiftGear(int gear);
    
    // Getters
    std::string getBrand() const;
    std::string getModel() const;
    int getYear() const;
    int getCurrentSpeed() const;
    bool isRunning() const;
    double getOdometer() const;
    
    // Get parts (for direct access if needed)
    Engine* getEngine() const;
    Transmission* getTransmission() const;
    Suspension* getSuspension() const;
    FuelTank* getFuelTank() const;
};

