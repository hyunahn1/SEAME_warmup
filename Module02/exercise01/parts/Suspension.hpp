/**
 * @file Suspension.hpp
 * @brief Suspension class header - Implements IPart interface
 * 
 * Audi R8 V10 Performance Suspension Specifications:
 * - Type: Audi Magnetic Ride (Adaptive suspension)
 * - Front: Double wishbone with adjustable magnetic dampers
 * - Rear: Double wishbone with adjustable magnetic dampers
 * - Ride height adjustable
 * - Modes: Normal, Sport, Track
 */

#pragma once

#include "../IPart.hpp"
#include <iostream>
#include <string>

/**
 * @class Suspension
 * @brief Represents an Audi R8 V10 Performance suspension system
 * 
 * Implements IPart interface for the Audi Magnetic Ride adaptive suspension system.
 */
class Suspension : public IPart {
private:
    // Basic part information
    std::string _name;
    std::string _manufacturer;
    double _weight;  // kg
    
    // Suspension-specific attributes
    std::string _type;              // "Magnetic Ride Adaptive"
    std::string _frontType;         // "Double Wishbone"
    std::string _rearType;          // "Double Wishbone"
    bool _isAdjustable;             // true for Magnetic Ride
    int _rideHeightMm;              // mm (can be lowered)
    int _normalRideHeight;          // mm (default)
    int _minRideHeight;             // mm (track mode)
    
    // Suspension state
    std::string _mode;              // "Normal", "Sport", "Track"
    int _damperStiffness;           // 1-10 (1=soft, 10=stiff)
    double _compressionRate;        // mm/s
    double _reboundRate;            // mm/s
    
public:
    // Orthodox Canonical Form
    Suspension();
    Suspension(std::string name, std::string manufacturer, double weight,
               std::string type, std::string frontType, std::string rearType,
               bool isAdjustable, int normalRideHeight, int minRideHeight);
    Suspension(const Suspension& other);
    Suspension& operator=(const Suspension& other);
    ~Suspension();
    
    // IPart interface implementation
    void print() const override;
    std::string getInfo() const override;
    std::string getName() const override;
    std::string getManufacturer() const override;
    double getWeight() const override;
    void inspect() const override;
    
    // Suspension-specific methods
    void setMode(std::string mode);
    void adjustRideHeight(int heightMm);
    void lowerForTrack();
    void raiseToNormal();
    void adjustDamperStiffness(int stiffness);
    
    // Getters
    std::string getMode() const;
    int getRideHeight() const;
    int getDamperStiffness() const;
};

