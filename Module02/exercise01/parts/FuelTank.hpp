/**
 * @file FuelTank.hpp
 * @brief FuelTank class header - Implements IPart interface
 * 
 * Audi R8 V10 Performance Fuel Tank Specifications:
 * - Capacity: 73 liters
 * - Material: Aluminum
 * - Fuel type: Premium gasoline (98 RON minimum)
 * - Fuel consumption: ~12.6 L/100km (combined)
 */

#pragma once

#include "../IPart.hpp"
#include <iostream>
#include <string>

/**
 * @class FuelTank
 * @brief Represents an Audi R8 V10 Performance fuel tank
 * 
 * Implements IPart interface for the fuel storage system.
 */
class FuelTank : public IPart {
private:
    // Basic part information
    std::string _name;
    std::string _manufacturer;
    double _weight;  // kg (empty tank)
    
    // FuelTank-specific attributes
    double _capacityLiters;         // Maximum capacity in liters
    std::string _material;          // "Aluminum"
    std::string _fuelType;          // "Premium Gasoline (98 RON)"
    double _fuelConsumptionRate;    // L/100km
    
    // FuelTank state
    double _currentFuelLiters;      // Current fuel amount
    double _fuelTemperature;        // Celsius
    bool _capClosed;                // Fuel cap status
    
public:
    // Orthodox Canonical Form
    FuelTank();
    FuelTank(std::string name, std::string manufacturer, double weight,
             double capacityLiters, std::string material, std::string fuelType,
             double fuelConsumptionRate);
    FuelTank(const FuelTank& other);
    FuelTank& operator=(const FuelTank& other);
    ~FuelTank();
    
    // IPart interface implementation
    void print() const override;
    std::string getInfo() const override;
    std::string getName() const override;
    std::string getManufacturer() const override;
    double getWeight() const override;
    void inspect() const override;
    
    // FuelTank-specific methods
    void refuel(double liters);
    void consumeFuel(double liters);
    void openCap();
    void closeCap();
    double getFuelPercentage() const;
    double getRange() const;  // Estimated range in km
    
    // Getters
    double getCurrentFuel() const;
    double getCapacity() const;
    bool isEmpty() const;
    bool isFull() const;
    bool isCapClosed() const;
};

