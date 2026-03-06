/**
 * @file Car.hpp
 * @brief Car class header - Orthodox Canonical Form demonstration
 */

#pragma once

#include <string>
#include <iostream>

/**
 * @class Car
 * @brief Simple car class with name and speed properties
 * Demonstrates Orthodox Canonical Form implementation
 */
class Car {
    private:
        std::string name;   ///< Car name/model
        int speed;          ///< Current speed
    
    public:
        // Orthodox Canonical Form (Required 4 functions)
        Car();                              ///< Default constructor
        Car(const Car& other);             ///< Copy constructor
        Car& operator=(const Car& other);  ///< Copy assignment operator
        ~Car();                            ///< Destructor
        
        // Setters
        void setName(std::string n);  ///< Set car name
        void setSpeed(int s);         ///< Set car speed
        
        // Getters
        std::string getName() const;  ///< Get car name
        int getSpeed() const;         ///< Get car speed
        
        // Display
        void display() const;  ///< Display car information
};