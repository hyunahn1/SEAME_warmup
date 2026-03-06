/**
 * @file main.cpp
 * @brief Audi R8 V10 Performance Demonstration - Module02 Exercise 01
 * 
 * This program demonstrates:
 * 1. IPart interface (abstraction)
 * 2. Multiple part classes implementing IPart (polymorphism)
 * 3. Smart pointers (unique_ptr) for automatic memory management
 * 4. Composition (Car HAS-A parts)
 * 5. RAII (Resource Acquisition Is Initialization)
 * 6. Orthodox Canonical Form
 * 
 * The car is modeled in extreme detail as requested by Module02 Exercise 01.
 */

#include "Car.hpp"
#include <iostream>

void separator() {
    std::cout << "\n" << std::string(60, '=') << "\n" << std::endl;
}

void pressEnterToContinue() {
    std::cout << "\n[Press Enter to continue...]" << std::endl;
    std::cin.get();
}

int main() {
    std::cout << "╔══════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                                                          ║" << std::endl;
    std::cout << "║      AUDI R8 V10 PERFORMANCE (2024) - DETAILED MODEL    ║" << std::endl;
    std::cout << "║                                                          ║" << std::endl;
    std::cout << "║        Module 02 - Exercise 01                           ║" << std::endl;
    std::cout << "║        Smart Pointers & Part-Based Architecture         ║" << std::endl;
    std::cout << "║                                                          ║" << std::endl;
    std::cout << "╚══════════════════════════════════════════════════════════╝" << std::endl;
    
    separator();
    
    // ===== 1. CREATE CAR =====
    std::cout << "[1] CREATING AUDI R8 V10 PERFORMANCE" << std::endl;
    separator();
    
    // Using unique_ptr for automatic memory management!
    // When this goes out of scope, everything is automatically deleted!
    Car gt3("Audi", "R8 V10 Performance", 2024, "Suzuka Gray");
    
    separator();
    
    // ===== 2. DISPLAY CAR INFORMATION =====
    std::cout << "[2] CAR INFORMATION" << std::endl;
    separator();
    
    gt3.printCarInfo();
    
    separator();
    
    // ===== 3. INSPECT ALL PARTS =====
    std::cout << "[3] FULL PARTS INSPECTION" << std::endl;
    std::cout << "Demonstrating polymorphism: all parts implement IPart interface" << std::endl;
    separator();
    
    gt3.inspectAllParts();
    
    separator();
    
    // ===== 4. START THE CAR =====
    std::cout << "[4] STARTING THE CAR" << std::endl;
    separator();
    
    gt3.start();
    
    separator();
    
    // ===== 5. NORMAL DRIVING MODE =====
    std::cout << "[5] NORMAL DRIVING MODE" << std::endl;
    separator();
    
    gt3.setDriveMode("Normal");
    std::cout << "\nAccelerating to 100 km/h..." << std::endl;
    gt3.accelerate(100);
    
    std::cout << "\nDriving 50 km..." << std::endl;
    gt3.drive(50);
    
    std::cout << "\nBraking..." << std::endl;
    gt3.brake(50);
    
    separator();
    
    // ===== 6. SPORT MODE =====
    std::cout << "[6] SPORT MODE" << std::endl;
    separator();
    
    gt3.setDriveMode("Sport");
    std::cout << "\nAccelerating to 200 km/h..." << std::endl;
    gt3.accelerate(200);
    
    std::cout << "\nManual gear shift demonstration..." << std::endl;
    gt3.getTransmission()->toggleAutoMode();
    gt3.shiftGear(5);
    gt3.shiftGear(6);
    gt3.shiftGear(7);
    
    separator();
    
    // ===== 7. TRACK MODE =====
    std::cout << "[7] TRACK MODE - MAXIMUM PERFORMANCE!" << std::endl;
    separator();
    
    gt3.activateTrackMode();
    
    std::cout << "\nAccelerating to maximum speed..." << std::endl;
    gt3.accelerate(320);  // Top speed!
    
    std::cout << "\nEngine at high RPM..." << std::endl;
    gt3.getEngine()->rev(8400);  // Max power RPM
    
    std::cout << "\nDriving on track (100 km)..." << std::endl;
    gt3.drive(100);
    
    separator();
    
    // ===== 8. PART-SPECIFIC FEATURES =====
    std::cout << "[8] DEMONSTRATING PART-SPECIFIC FEATURES" << std::endl;
    separator();
    
    std::cout << "Engine Features:" << std::endl;
    gt3.getEngine()->inspect();
    std::cout << std::endl;
    
    std::cout << "Transmission Features:" << std::endl;
    gt3.getTransmission()->inspect();
    std::cout << std::endl;
    
    std::cout << "Suspension Features:" << std::endl;
    gt3.getSuspension()->inspect();
    std::cout << std::endl;
    
    std::cout << "Fuel Tank Status:" << std::endl;
    gt3.getFuelTank()->inspect();
    
    separator();
    
    // ===== 9. REFUELING =====
    std::cout << "[9] REFUELING" << std::endl;
    separator();
    
    gt3.refuel(30);
    
    separator();
    
    // ===== 10. PRINT ALL PARTS (POLYMORPHISM) =====
    std::cout << "[10] DETAILED PARTS LIST" << std::endl;
    std::cout << "All parts accessed through IPart interface (polymorphism)" << std::endl;
    separator();
    
    gt3.printAllParts();
    
    separator();
    
    // ===== 11. STOP THE CAR =====
    std::cout << "[11] STOPPING THE CAR" << std::endl;
    separator();
    
    gt3.stop();
    
    separator();
    
    // ===== 12. FINAL STATUS =====
    std::cout << "[12] FINAL STATUS" << std::endl;
    separator();
    
    gt3.printCarInfo();
    
    separator();
    
    // ===== SUMMARY =====
    std::cout << "╔══════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║                    DEMONSTRATION COMPLETE                ║" << std::endl;
    std::cout << "╚══════════════════════════════════════════════════════════╝" << std::endl;
    
    std::cout << "\n[OK] OOP Concepts Demonstrated:" << std::endl;
    std::cout << "   [[OK]] Abstraction (IPart interface)" << std::endl;
    std::cout << "   [[OK]] Encapsulation (private members, getters/setters)" << std::endl;
    std::cout << "   [[OK]] Inheritance (all parts inherit from IPart)" << std::endl;
    std::cout << "   [[OK]] Polymorphism (IPart interface, virtual functions)" << std::endl;
    std::cout << "   [[OK]] Composition (Car HAS-A parts)" << std::endl;
    std::cout << "   [[OK]] Smart Pointers (unique_ptr for automatic memory management)" << std::endl;
    std::cout << "   [[OK]] RAII (Resource Acquisition Is Initialization)" << std::endl;
    std::cout << "   [[OK]] Orthodox Canonical Form (all classes)" << std::endl;
    
    std::cout << "\n[OK] Smart Pointer Benefits:" << std::endl;
    std::cout << "   [[OK]] No manual delete needed!" << std::endl;
    std::cout << "   [[OK]] No memory leaks!" << std::endl;
    std::cout << "   [[OK]] No dangling pointers!" << std::endl;
    std::cout << "   [[OK]] Exception safe!" << std::endl;
    std::cout << "   [[OK]] Automatic cleanup when Car goes out of scope!" << std::endl;
    
    std::cout << "\n[OK] Car Details:" << std::endl;
    std::cout << "   [[OK]] Audi R8 V10 Performance (2024) modeled in extreme detail" << std::endl;
    std::cout << "   [[OK]] 5.2L V10 FSI engine with 562 HP" << std::endl;
    std::cout << "   [[OK]] Quattro AWD system for superior handling" << std::endl;
    std::cout << "   [[OK]] 6 different part types (Engine, Wheel, Brake, etc.)" << std::endl;
    std::cout << "   [[OK]] 13 total part instances (1 engine, 4 wheels, 4 brakes, etc.)" << std::endl;
    std::cout << "   [[OK]] All parts implement IPart interface" << std::endl;
    std::cout << "   [[OK]] All parts managed by unique_ptr" << std::endl;
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "Destructors will now be called automatically..." << std::endl;
    std::cout << "Watch how smart pointers clean up everything!" << std::endl;
    std::cout << std::string(60, '=') << "\n" << std::endl;
    
    return 0;
    // Car and all its parts are automatically destroyed here!
    // No memory leaks! Smart pointers handle everything! ✨
}

