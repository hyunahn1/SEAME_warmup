/**
 * @file Car.hpp
 * @brief Car class header - Concrete implementation of Vehicle
 */

#pragma once

#include "Vehicle.hpp"
#include "Engine.hpp"

/**
 * @class Car
 * @brief Concrete car class that implements Vehicle
 * Demonstrates inheritance, composition, and encapsulation
 */
class Car : public Vehicle {
protected:
    Engine _engine;     ///< Engine component (composition!)
    int _currentSpeed;  ///< Current speed in km/h
    int _maxSpeed;      ///< Maximum speed in km/h
    
public:
    // Orthodox Canonical Form
    Car();  ///< Default constructor
    Car(std::string brand, std::string model, int year, 
        std::string engineType, int horsepower, int maxSpeed);  ///< Parameterized constructor
    Car(const Car& other);              ///< Copy constructor
    Car& operator=(const Car& other);   ///< Copy assignment operator
    virtual ~Car();                     ///< Virtual destructor
    
    // Implement pure virtual functions
    void start() override;   ///< Start the car
    void stop() override;    ///< Stop the car
    
    // Additional car functions
    void accelerate(int speed);  ///< Increase speed
    void brake(int speed);       ///< Decrease speed
    
    // Function overloading (polymorphism!)
    void setSpeed(int speed);              ///< Set speed (int)
    void setSpeed(double speed);           ///< Set speed (double)
    void setSpeed(int speed, int maxSpeed); ///< Set both speeds
    
    // Getters
    int getCurrentSpeed() const;   ///< Get current speed
    int getMaxSpeed() const;       ///< Get max speed
    Engine& getEngine();           ///< Get engine reference
    
    // Display (implement pure virtual)
    void display() const override;  ///< Display car information
    
    // Override honk
    void honk() const override;  ///< Custom honk sound
};

