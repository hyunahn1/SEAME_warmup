/**
 * @file IVehicle.hpp
 * @brief Vehicle interface - Pure abstract class
 * Demonstrates abstraction in OOP
 */

#pragma once

#include <string>

/**
 * @interface IVehicle
 * @brief Pure interface for all vehicles
 * Contains only pure virtual functions (no implementation)
 */
class IVehicle {
public:
    /**
     * @brief Start the vehicle (pure virtual)
     */
    virtual void start() = 0;
    
    /**
     * @brief Stop the vehicle (pure virtual)
     */
    virtual void stop() = 0;
    
    /**
     * @brief Display vehicle information (pure virtual)
     */
    virtual void display() const = 0;
    
    /**
     * @brief Virtual destructor
     */
    virtual ~IVehicle() {}
};

