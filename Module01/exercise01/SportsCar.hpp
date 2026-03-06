/**
 * @file SportsCar.hpp
 * @brief SportsCar class header - Inherits from Car
 */

#pragma once

#include "Car.hpp"

/**
 * @class SportsCar
 * @brief Sports car class that inherits from Car
 * Adds top speed property and overrides drive() method
 */
class SportsCar : public Car {  // Inheritance!
    private:
        int topSpeed;  ///< Maximum speed in km/h
    
    public:
        // Orthodox Canonical Form (Required 4 functions)
        SportsCar();                                    ///< Default constructor
        SportsCar(const SportsCar& other);             ///< Copy constructor
        SportsCar& operator=(const SportsCar& other);  ///< Copy assignment operator
        ~SportsCar();                                  ///< Destructor
        
        // Parameterized constructor
        SportsCar(std::string m, std::string mod, int y, int ts);
        
        // Setter
        void setTopSpeed(int ts);  ///< Set top speed
        
        // Getter
        int getTopSpeed() const;   ///< Get top speed
        
        // Override drive method
        void drive() override;  ///< Drive the sports car (overridden)
};

