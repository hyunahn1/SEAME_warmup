/**
 * @file main.cpp
 * @brief Comprehensive OOP demonstration
 * 
 * Demonstrates all main OOP concepts:
 * 1. Abstraction (IVehicle interface, Vehicle abstract class)
 * 2. Encapsulation (private/protected members, getters/setters)
 * 3. Inheritance (Car <- Vehicle, SportsCar <- Car, ElectricCar <- Car)
 * 4. Polymorphism (function overriding, function overloading, runtime polymorphism)
 * 5. Modularity (multiple files, separate classes)
 */

#include "Car.hpp"
#include "SportsCar.hpp"
#include "ElectricCar.hpp"
#include <vector>

void separator() {
    std::cout << "\n" << std::string(50, '=') << "\n" << std::endl;
}

int main() {
    std::cout << "===============================================" << std::endl;
    std::cout << "   SOFTWARE DEFINED CAR - OOP DEMONSTRATION  " << std::endl;
    std::cout << "===============================================" << std::endl;
    
    separator();
    
    // ===== 1. ABSTRACTION & ENCAPSULATION =====
    std::cout << "[1] ABSTRACTION & ENCAPSULATION" << std::endl;
    std::cout << "Creating concrete implementations of abstract Vehicle..." << std::endl;
    separator();
    
    Car car1("BMW", "M5", 2024, "Gasoline", 600, 305);
    car1.display();
    
    separator();
    
    // ===== 2. INHERITANCE =====
    std::cout << "[2] INHERITANCE" << std::endl;
    std::cout << "Creating SportsCar (inherits from Car)..." << std::endl;
    separator();
    
    SportsCar sports1("Porsche", "911 Turbo", 2024, "Twin-Turbo", 640, 320, 330);
    sports1.display();
    
    separator();
    
    std::cout << "Creating ElectricCar (inherits from Car)..." << std::endl;
    separator();
    
    ElectricCar electric1("Tesla", "Model S Plaid", 2024, 1020, 322, 100, 637);
    electric1.display();
    
    separator();
    
    // ===== 3. POLYMORPHISM - Function Overriding =====
    std::cout << "[3] POLYMORPHISM - Function Overriding" << std::endl;
    std::cout << "Starting different vehicles (same interface, different behavior)..." << std::endl;
    separator();
    
    car1.start();
    std::cout << std::endl;
    
    sports1.start();
    std::cout << std::endl;
    
    electric1.start();
    
    separator();
    
    // ===== 4. POLYMORPHISM - Function Overloading =====
    std::cout << "[4] POLYMORPHISM - Function Overloading" << std::endl;
    std::cout << "Testing setSpeed() with different parameter types..." << std::endl;
    separator();
    
    car1.setSpeed(100);           // int
    car1.setSpeed(150.5);         // double
    car1.setSpeed(180, 305);      // int, int
    
    separator();
    
    // ===== 5. POLYMORPHISM - Runtime (via pointers) =====
    std::cout << "[5] POLYMORPHISM - Runtime (Pointers)" << std::endl;
    std::cout << "Using Vehicle pointers for different car types..." << std::endl;
    separator();
    
    // Create vector of Vehicle pointers (polymorphism!)
    std::vector<Vehicle*> vehicles;
    vehicles.push_back(&car1);
    vehicles.push_back(&sports1);
    vehicles.push_back(&electric1);
    
    std::cout << "Testing honk() through Vehicle pointers:" << std::endl;
    for (size_t i = 0; i < vehicles.size(); i++) {
        vehicles[i]->honk();
    }
    
    separator();
    
    // ===== 6. CLASS-SPECIFIC FEATURES =====
    std::cout << "[6] CLASS-SPECIFIC FEATURES" << std::endl;
    separator();
    
    std::cout << "SportsCar Features:" << std::endl;
    sports1.accelerate(100);
    sports1.activateTurbo();
    sports1.driftMode();
    separator();
    
    std::cout << "ElectricCar Features:" << std::endl;
    electric1.checkBattery();
    electric1.charge(20);
    electric1.ecoMode();
    separator();
    
    // ===== 7. COMPOSITION (Engine) =====
    std::cout << "[7] COMPOSITION - Engine Component" << std::endl;
    std::cout << "Accessing Engine through Car..." << std::endl;
    separator();
    
    Engine& engine = car1.getEngine();
    std::cout << "Engine Type: " << engine.getType() << std::endl;
    std::cout << "Engine Power: " << engine.getHorsepower() << " HP" << std::endl;
    engine.revEngine();
    
    separator();
    
    // ===== 8. COPY CONSTRUCTOR & ASSIGNMENT =====
    std::cout << "[8] ORTHODOX CANONICAL FORM" << std::endl;
    separator();
    
    std::cout << "Testing Copy Constructor:" << std::endl;
    SportsCar sports2(sports1);  // Copy constructor
    sports2.display();
    
    separator();
    
    std::cout << "Testing Copy Assignment Operator:" << std::endl;
    SportsCar sports3;
    sports3 = sports1;  // Copy assignment
    sports3.display();
    
    separator();
    
    // ===== 9. FINAL DISPLAY =====
    std::cout << "[9] FINAL STATE - All Vehicles" << std::endl;
    separator();
    
    std::cout << "Displaying all vehicles through polymorphism:" << std::endl;
    for (size_t i = 0; i < vehicles.size(); i++) {
        vehicles[i]->display();
        std::cout << std::endl;
    }
    
    separator();
    
    // ===== 10. CLEANUP =====
    std::cout << "[10] STOPPING ALL VEHICLES" << std::endl;
    separator();
    
    car1.stop();
    sports1.stop();
    electric1.stop();
    
    separator();
    
    std::cout << "===============================================" << std::endl;
    std::cout << "        DEMONSTRATION COMPLETE!              " << std::endl;
    std::cout << "===============================================" << std::endl;
    
    std::cout << "\nOOP Concepts Demonstrated:" << std::endl;
    std::cout << "   [OK] Abstraction (IVehicle, Vehicle)" << std::endl;
    std::cout << "   [OK] Encapsulation (private/protected/public)" << std::endl;
    std::cout << "   [OK] Inheritance (Car -> SportsCar, ElectricCar)" << std::endl;
    std::cout << "   [OK] Polymorphism (Overriding, Overloading, Runtime)" << std::endl;
    std::cout << "   [OK] Modularity (Multiple files)" << std::endl;
    std::cout << "   [OK] Composition (Engine in Car)" << std::endl;
    std::cout << "   [OK] Orthodox Canonical Form (All classes)" << std::endl;
    
    std::cout << "\n=== Destructors will be called automatically ===" << std::endl;
    return 0;
}

