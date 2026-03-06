/**
 * @file main.cpp
 * @brief Test Orthodox Canonical Form implementation
 * 
 * This program demonstrates:
 * - Default constructor
 * - Copy constructor
 * - Copy assignment operator
 * - Destructor
 */

#include "Car.hpp"

/**
 * @brief Main function to test Orthodox Canonical Form
 * @return 0 on success
 */
int main() {
    // Test 1: Default constructor
    std::cout << "=== Creating car1 ===" << std::endl;
    Car car1;
    car1.setName("Porsche");
    car1.setSpeed(200);
    car1.display();
    
    // Test 2: Copy constructor
    std::cout << "\n=== Copy constructor ===" << std::endl;
    Car car2(car1);  // Calls copy constructor
    car2.display();
    
    // Test 3: Copy assignment operator
    std::cout << "\n=== Copy assignment ===" << std::endl;
    Car car3;
    car3 = car1;  // Calls copy assignment operator
    car3.display();
    
    // Test 4: Destructors will be called automatically
    std::cout << "\n=== Destructors ===" << std::endl;
    return 0;
}