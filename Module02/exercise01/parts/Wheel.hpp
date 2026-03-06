/**
 * @file Wheel.hpp
 * @brief Wheel class header - Implements IPart interface
 * 
 * Audi R8 V10 Performance Wheel Specifications:
 * - Front: 19" x 8.5J
 * - Rear: 19" x 11.0J
 * - Tires: Michelin Pilot Sport 4S
 * - Front tire: 245/35 ZR19
 * - Rear tire: 305/30 ZR19
 */

#pragma once

#include "../IPart.hpp"
#include <iostream>

/**
 * @class Wheel
 * @brief Represents an Audi R8 V10 Performance wheel with tire
 * 
 * Implements IPart interface for high-performance wheels and tires.
 */
class Wheel : public IPart {
private:
    // Basic part information
    std::string _name;
    std::string _manufacturer;
    double _weight;  // kg (wheel + tire)
    
    // Wheel-specific attributes
    int _diameter;              // inches
    double _width;              // inches
    std::string _material;      // "Cast Aluminum"
    std::string _finish;        // "Titanium Gray", etc.
    std::string _position;      // "Front-Left", "Front-Right", "Rear-Left", "Rear-Right"
    
    // Tire attributes
    std::string _tireManufacturer;  // "Michelin"
    std::string _tireModel;         // "Pilot Sport 4S"
    std::string _tireSize;          // "245/35 ZR19" or "305/30 ZR19"
    int _tireWidth;                 // mm
    int _aspectRatio;               // percentage
    double _tirePressure;           // PSI
    double _treadDepth;             // mm
    
public:
    // Orthodox Canonical Form
    Wheel();
    Wheel(std::string name, std::string manufacturer, double weight,
          int diameter, double width, std::string material, std::string finish,
          std::string position, std::string tireManufacturer, std::string tireModel,
          std::string tireSize, int tireWidth, int aspectRatio);
    Wheel(const Wheel& other);
    Wheel& operator=(const Wheel& other);
    ~Wheel();
    
    // IPart interface implementation
    void print() const override;
    std::string getInfo() const override;
    std::string getName() const override;
    std::string getManufacturer() const override;
    double getWeight() const override;
    void inspect() const override;
    
    // Wheel-specific methods
    void rotate();
    void checkPressure();
    void inflateTire(double targetPSI);
    void checkTread();
    
    // Getters
    int getDiameter() const;
    std::string getPosition() const;
    double getTirePressure() const;
    std::string getTireInfo() const;
};

