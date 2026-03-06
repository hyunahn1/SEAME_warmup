/**
 * @file Car.hpp
 * @brief Car class header - Base class for inheritance
 */

#pragma once

#include <string>
#include <iostream>

/**
 * @class Car
 * @brief Base car class with make, model, and year
 * Demonstrates inheritance and Orthodox Canonical Form
 */
class Car {
    protected:  // protected for inheritance!
        std::string make;   ///< Car manufacturer (e.g., BMW, Audi)
        std::string model;  ///< Car model (e.g., M5, A4)
        int year;           ///< Manufacturing year
    
    public:
        // Orthodox Canonical Form (Required 4 functions)
        Car();                              ///< Default constructor
        Car(const Car& other);             ///< Copy constructor
        Car& operator=(const Car& other);  ///< Copy assignment operator
        virtual ~Car();                    ///< Virtual destructor (for inheritance)
        
        // Parameterized constructor
        Car(std::string m, std::string mod, int y);
        
        // Setters
        void setMake(std::string m);   ///< Set car make
        void setModel(std::string m);  ///< Set car model
        void setYear(int y);           ///< Set car year
        
        // Getters
        std::string getMake() const;   ///< Get car make
        std::string getModel() const;  ///< Get car model
        int getYear() const;           ///< Get car year
        
        // Virtual function (can be overridden)
        virtual void drive();  ///< Drive the car
};
