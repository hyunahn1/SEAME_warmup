/**
 * @file Transmission.hpp
 * @brief Transmission class header - Implements IPart interface
 * 
 * Audi R8 V10 Performance Transmission Specifications:
 * - Type: 7-speed S tronic (Dual-Clutch)
 * - Shift time: ~120ms
 * - Modes: Normal, Sport, Manual
 */

#pragma once

#include "../IPart.hpp"
#include <iostream>
#include <string>

/**
 * @class Transmission
 * @brief Represents an Audi R8 V10 Performance transmission
 * 
 * Implements IPart interface for the high-performance S tronic dual-clutch transmission.
 */
class Transmission : public IPart {
private:
    // Basic part information
    std::string _name;
    std::string _manufacturer;
    double _weight;  // kg
    
    // Transmission-specific attributes
    std::string _type;          // "7-speed S tronic"
    int _gearCount;             // 7 for S tronic
    bool _isDualClutch;         // true for S tronic
    int _shiftTimeMs;           // Milliseconds (~120 for S tronic)
    
    // Transmission state
    int _currentGear;           // 0 = Neutral, 1-7 = Gears, -1 = Reverse
    std::string _driveMode;     // "Normal", "Sport", "Sport Plus"
    bool _isAutoMode;           // true for automatic, false for manual mode
    double _temperature;        // Celsius
    double _clutchWear;         // Percentage (0-100)
    
public:
    // Orthodox Canonical Form
    Transmission();
    Transmission(std::string name, std::string manufacturer, double weight,
                 std::string type, int gearCount, bool isDualClutch, int shiftTimeMs);
    Transmission(const Transmission& other);
    Transmission& operator=(const Transmission& other);
    ~Transmission();
    
    // IPart interface implementation
    void print() const override;
    std::string getInfo() const override;
    std::string getName() const override;
    std::string getManufacturer() const override;
    double getWeight() const override;
    void inspect() const override;
    
    // Transmission-specific methods
    void shiftUp();
    void shiftDown();
    void shiftToGear(int gear);
    void setDriveMode(std::string mode);
    void toggleAutoMode();
    void engage();
    void disengage();
    
    // Getters
    int getCurrentGear() const;
    std::string getDriveMode() const;
    bool isAutoMode() const;
    double getTemperature() const;
    std::string getGearDisplay() const;
};

