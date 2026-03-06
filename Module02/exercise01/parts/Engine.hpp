/**
 * @file Engine.hpp
 * @brief Engine class header - Implements IPart interface
 * 
 * Audi R8 V10 Performance Engine Specifications:
 * - Type: 5.2L V10 FSI naturally aspirated
 * - Power: 562 HP @ 8,700 RPM
 * - Torque: 550 Nm (405 lb-ft) @ 6,400 RPM
 * - Redline: 8,700 RPM
 */

#pragma once

#include "../IPart.hpp"
#include <iostream>

/**
 * @class Engine
 * @brief Represents an Audi R8 V10 Performance engine
 * 
 * Implements IPart interface for the high-performance naturally aspirated
 * 5.2L V10 FSI engine used in the R8.
 */
class Engine : public IPart {
private:
    // Basic part information
    std::string _name;
    std::string _manufacturer;
    double _weight;  // kg
    
    // Engine-specific attributes
    std::string _engineType;      // "5.2L V10 FSI"
    int _horsepower;              // HP
    int _maxRPM;                  // Maximum RPM
    double _displacement;         // Liters
    int _torque;                  // Nm
    int _torqueRPM;               // RPM at max torque
    std::string _fuelType;        // "Premium Gasoline"
    int _cylinders;               // Number of cylinders (10 for V10)
    std::string _aspiration;      // "Naturally Aspirated"
    
    // Engine state
    bool _isRunning;
    int _currentRPM;
    double _temperature;          // Celsius
    
public:
    // Orthodox Canonical Form
    Engine();
    Engine(std::string name, std::string manufacturer, double weight,
           std::string engineType, int horsepower, int maxRPM,
           double displacement, int torque, int torqueRPM,
           std::string fuelType, int cylinders, std::string aspiration);
    Engine(const Engine& other);
    Engine& operator=(const Engine& other);
    ~Engine();
    
    // IPart interface implementation
    void print() const override;
    std::string getInfo() const override;
    std::string getName() const override;
    std::string getManufacturer() const override;
    double getWeight() const override;
    void inspect() const override;
    
    // Engine-specific methods
    void start();
    void stop();
    void rev(int targetRPM);
    void idle();
    
    // Getters
    int getHorsepower() const;
    int getCurrentRPM() const;
    double getTemperature() const;
    bool isRunning() const;
    std::string getEngineType() const;
    double getDisplacement() const;
};

