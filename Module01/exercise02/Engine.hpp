/**
 * @file Engine.hpp
 * @brief Engine class header - Demonstrates composition
 */

#pragma once

#include <string>
#include <iostream>

/**
 * @class Engine
 * @brief Represents a vehicle engine
 * Demonstrates encapsulation and composition
 */
class Engine {
private:
    std::string _type;  ///< Engine type ("Gasoline", "Diesel", "Hybrid")
    int _horsepower;    ///< Engine power in HP
    bool _isRunning;    ///< Current running state
    
public:
    // Orthodox Canonical Form
    Engine();                                ///< Default constructor
    Engine(std::string type, int horsepower); ///< Parameterized constructor
    Engine(const Engine& other);            ///< Copy constructor
    Engine& operator=(const Engine& other); ///< Copy assignment operator
    ~Engine();                              ///< Destructor
    
    // Engine operations
    void startEngine();   ///< Start the engine
    void stopEngine();    ///< Stop the engine
    void revEngine();     ///< Rev the engine
    
    // Getters
    std::string getType() const;  ///< Get engine type
    int getHorsepower() const;    ///< Get horsepower
    bool isRunning() const;       ///< Check if engine is running
    
    // Setters
    void setType(std::string type);      ///< Set engine type
    void setHorsepower(int horsepower);  ///< Set horsepower
};

