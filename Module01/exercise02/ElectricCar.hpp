/**
 * @file ElectricCar.hpp
 * @brief ElectricCar class header - Electric vehicle implementation
 */

#pragma once

#include "Car.hpp"

/**
 * @class ElectricCar
 * @brief Electric vehicle with battery instead of traditional engine
 * Demonstrates inheritance and composition variation
 */
class ElectricCar : public Car {
private:
    int _batteryCapacity;    ///< Battery capacity in kWh
    int _currentCharge;      ///< Current charge percentage (0-100)
    int _range;              ///< Range in km
    bool _isCharging;        ///< Charging status
    
public:
    // Orthodox Canonical Form
    ElectricCar();  ///< Default constructor
    ElectricCar(std::string brand, std::string model, int year,
                int horsepower, int maxSpeed, int batteryCapacity, int range);  ///< Parameterized constructor
    ElectricCar(const ElectricCar& other);          ///< Copy constructor
    ElectricCar& operator=(const ElectricCar& other); ///< Copy assignment operator
    ~ElectricCar();  ///< Destructor
    
    // Override functions
    void start() override;   ///< Start electric car
    void stop() override;    ///< Stop electric car
    void display() const override;  ///< Display electric car info
    void honk() const override;  ///< Electric honk (silent)
    
    // Electric car specific functions
    void charge(int percentage);  ///< Charge battery
    void checkBattery() const;    ///< Display battery status
    void ecoMode();               ///< Enable eco mode
    
    // Getters
    int getBatteryCapacity() const;  ///< Get battery capacity
    int getCurrentCharge() const;    ///< Get current charge
    int getRange() const;            ///< Get range
    bool isCharging() const;         ///< Check if charging
};

