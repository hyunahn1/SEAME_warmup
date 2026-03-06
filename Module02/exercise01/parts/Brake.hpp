/**
 * @file Brake.hpp
 * @brief Brake class header - Implements IPart interface
 * 
 * Audi R8 V10 Performance Brake Specifications:
 * - Type: Carbon-Ceramic Composite
 * - Front: 380mm x 38mm discs, 6-piston aluminum monobloc calipers
 * - Rear: 356mm x 32mm discs, 4-piston aluminum monobloc calipers
 * - Material: Carbon-ceramic composite
 * - Color: Red calipers
 */

#pragma once

#include "../IPart.hpp"
#include <iostream>

/**
 * @class Brake
 * @brief Represents an Audi R8 V10 Performance brake system
 * 
 * Implements IPart interface for high-performance carbon-ceramic brakes.
 */
class Brake : public IPart {
private:
    // Basic part information
    std::string _name;
    std::string _manufacturer;
    double _weight;  // kg
    
    // Brake-specific attributes
    std::string _type;          // "Carbon-Ceramic"
    std::string _position;      // "Front-Left", "Front-Right", "Rear-Left", "Rear-Right"
    int _discDiameter;          // mm (380 for front, 356 for rear)
    int _discThickness;         // mm (38mm front, 32mm rear)
    std::string _discMaterial;  // "Carbon-Ceramic Composite"
    int _pistonCount;           // 6 for front, 4 for rear
    std::string _caliperType;   // "Aluminum Monobloc"
    std::string _caliperColor;  // "Red"
    
    // Brake condition
    double _padThickness;       // mm (remaining pad material)
    double _discWear;           // mm (wear amount)
    double _temperature;        // Celsius
    bool _isEngaged;            // Currently braking?
    
public:
    // Orthodox Canonical Form
    Brake();
    Brake(std::string name, std::string manufacturer, double weight,
          std::string type, std::string position, int discDiameter, int discThickness,
          std::string discMaterial, int pistonCount, std::string caliperType,
          std::string caliperColor);
    Brake(const Brake& other);
    Brake& operator=(const Brake& other);
    ~Brake();
    
    // IPart interface implementation
    void print() const override;
    std::string getInfo() const override;
    std::string getName() const override;
    std::string getManufacturer() const override;
    double getWeight() const override;
    void inspect() const override;
    
    // Brake-specific methods
    void apply(int pressure);   // Apply brake with pressure percentage (0-100)
    void release();
    void checkPads();
    void checkDisc();
    void coolDown();
    
    // Getters
    std::string getPosition() const;
    double getPadThickness() const;
    double getTemperature() const;
    bool isEngaged() const;
};

