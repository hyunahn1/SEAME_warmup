/**
 * @file IPart.hpp
 * @brief IPart interface - Base interface for all car parts
 * 
 * Pure virtual interface that all car parts must implement.
 * Demonstrates abstraction and polymorphism.
 */

#pragma once

#include <string>

/**
 * @class IPart
 * @brief Pure virtual interface for car parts
 * 
 * All car parts (Engine, Wheel, Brake, etc.) must implement this interface.
 * This allows polymorphic handling of different parts.
 */
class IPart {
public:
    virtual ~IPart() {}
    
    /**
     * @brief Print part information to console
     */
    virtual void print() const = 0;
    
    /**
     * @brief Get detailed information about the part
     * @return String containing detailed part information
     */
    virtual std::string getInfo() const = 0;
    
    /**
     * @brief Get the name of the part
     * @return Part name
     */
    virtual std::string getName() const = 0;
    
    /**
     * @brief Get the manufacturer of the part
     * @return Manufacturer name
     */
    virtual std::string getManufacturer() const = 0;
    
    /**
     * @brief Get the weight of the part
     * @return Weight in kilograms
     */
    virtual double getWeight() const = 0;
    
    /**
     * @brief Inspect the part (check condition, maintenance status, etc.)
     */
    virtual void inspect() const = 0;
};

