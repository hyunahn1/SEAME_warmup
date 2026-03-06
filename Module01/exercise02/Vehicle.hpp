/**
 * @file Vehicle.hpp
 * @brief Abstract base class for all vehicles
 * Demonstrates abstraction and encapsulation
 */

#pragma once

#include "IVehicle.hpp"
#include <iostream>

/**
 * @class Vehicle
 * @brief Abstract base class implementing IVehicle
 * Contains common attributes and behaviors for all vehicles
 */
class Vehicle : public IVehicle {
protected:
    std::string _brand;  ///< Vehicle manufacturer
    std::string _model;  ///< Vehicle model
    int _year;           ///< Manufacturing year
    bool _isRunning;     ///< Current running state
    
public:
    // Orthodox Canonical Form
    Vehicle();                                ///< Default constructor
    Vehicle(std::string brand, std::string model, int year);  ///< Parameterized constructor
    Vehicle(const Vehicle& other);           ///< Copy constructor
    Vehicle& operator=(const Vehicle& other); ///< Copy assignment operator
    virtual ~Vehicle();                       ///< Virtual destructor
    
    // Getters
    std::string getBrand() const;   ///< Get brand
    std::string getModel() const;   ///< Get model
    int getYear() const;            ///< Get year
    bool isRunning() const;         ///< Check if running
    
    // Setters
    void setBrand(std::string brand);   ///< Set brand
    void setModel(std::string model);   ///< Set model
    void setYear(int year);             ///< Set year
    
    // Pure virtual functions (must be implemented by derived classes)
    virtual void start() = 0;
    virtual void stop() = 0;
    
    // Virtual function with default implementation
    virtual void honk() const;  ///< Make horn sound
    
    // Display (pure virtual)
    virtual void display() const = 0;
};

