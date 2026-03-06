/**
 * @file SportsCar.hpp
 * @brief SportsCar class header - Inherits from Car
 */

#pragma once

#include "Car.hpp"

/**
 * @class SportsCar
 * @brief High-performance sports car
 * Demonstrates inheritance and polymorphism
 */
class SportsCar : public Car {
private:
    int _topSpeed;       ///< Top speed in km/h
    bool _turboMode;     ///< Turbo boost status
    
public:
    // Orthodox Canonical Form
    SportsCar();  ///< Default constructor
    SportsCar(std::string brand, std::string model, int year,
              std::string engineType, int horsepower, int maxSpeed, int topSpeed);  ///< Parameterized constructor
    SportsCar(const SportsCar& other);          ///< Copy constructor
    SportsCar& operator=(const SportsCar& other); ///< Copy assignment operator
    ~SportsCar();  ///< Destructor
    
    // Override functions
    void start() override;   ///< Start with sports mode
    void display() const override;  ///< Display with sports car info
    void honk() const override;  ///< Sports car honk
    
    // Sports car specific functions
    void activateTurbo();   ///< Enable turbo mode
    void deactivateTurbo(); ///< Disable turbo mode
    void driftMode();       ///< Activate drift mode
    
    // Getters
    int getTopSpeed() const;     ///< Get top speed
    bool isTurboActive() const;  ///< Check turbo status
};

