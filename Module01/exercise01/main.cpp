/**
 * @file main.cpp
 * @brief Test inheritance and Orthodox Canonical Form
 * 
 * This program demonstrates:
 * - Inheritance (SportsCar inherits from Car)
 * - Function overriding
 * - Orthodox Canonical Form in inheritance hierarchy
 */

#include "Car.hpp"
#include "SportsCar.hpp"

/**
 * @brief Main function to test inheritance
 * @return 0 on success
 */
int main() {
    // Test 1: Base class (Car)
    std::cout << "=== Creating regular car ===" << std::endl;
    Car car1("BMW", "M5", 2024);
    car1.drive();
    
    std::cout << "\n=== Creating sports car ===" << std::endl;
    // Test 2: Derived class (SportsCar)
    SportsCar sports1("Porsche", "911", 2024, 330);
    sports1.drive();  // Overridden method
    
    std::cout << "\n=== Copy constructor test ===" << std::endl;
    // Test 3: Copy constructor
    SportsCar sports2(sports1);
    sports2.drive();
    
    std::cout << "\n=== Copy assignment test ===" << std::endl;
    // Test 4: Copy assignment operator
    SportsCar sports3;
    sports3 = sports1;
    sports3.drive();
    
    std::cout << "\n=== Polymorphism test ===" << std::endl;
    // Test 5: Polymorphism (pointer to base class)
    Car* carPtr = &sports1;
    carPtr->drive();  // Calls SportsCar::drive() due to virtual
    
    std::cout << "\n=== Destructors ===" << std::endl;
    return 0;
}

