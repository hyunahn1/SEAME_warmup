# Module 02 - Exercise 01

##  Overview

This project models an **Audi R8 V10 Performance (2024)** in extreme detail using C++ OOP principles and modern C++ features (smart pointers).

##  Learning Objectives

- **IPart Interface**: All car parts implement a common interface for polymorphism
- **Smart Pointers**: Using `unique_ptr` for automatic memory management (no manual `delete` needed!)
- **Composition**: Car HAS-A parts (Engine, Wheels, Brakes, etc.)
- **RAII**: Resource Acquisition Is Initialization
- **Polymorphism**: All parts accessed through IPart interface
- **Detailed Modeling**: Real-world Audi R8 V10 Performance specifications

##  Architecture

```
┌─────────────────────────────────────────┐
│           IPart (Interface)             │
│  • print(), getInfo(), inspect()        │
└──────────────┬──────────────────────────┘
               │
      ┌────────┼────────┬─────────┬─────────┬──────────┐
      │        │        │         │         │          │
  ┌───▼──┐ ┌──▼───┐ ┌──▼───┐ ┌──▼────┐ ┌──▼─────┐ ┌──▼──────┐
  │Engine│ │Wheel │ │Brake │ │Trans- │ │Suspen- │ │FuelTank │
  │      │ │      │ │      │ │mission│ │sion    │ │         │
  └──────┘ └──────┘ └──────┘ └───────┘ └────────┘ └─────────┘
     │         │        │        │         │           │
     └─────────┴────────┴────────┴─────────┴───────────┘
                         │
              unique_ptr로 관리
                         │
┌────────────────────────▼────────────────────────┐
│                    Car                          │
│  • unique_ptr<Engine> engine_                   │
│  • vector<unique_ptr<Wheel>> wheels_ (4개)      │
│  • vector<unique_ptr<Brake>> brakes_ (4개)      │
│  • unique_ptr<Transmission> transmission_       │
│  • unique_ptr<Suspension> suspension_           │
│  • unique_ptr<FuelTank> fuelTank_               │
└─────────────────────────────────────────────────┘
```

##  Audi R8 V10 Performance (2024) Specifications

### Engine
- **Type**: 5.2L V10 FSI naturally aspirated
- **Power**: 562 HP @ 8,700 RPM
- **Torque**: 550 Nm (405 lb-ft) @ 6,400 RPM
- **Redline**: 8,700 RPM
- **Cylinders**: 10 (V-configuration)
- **Fuel**: Premium Gasoline (98 RON minimum)

### Drivetrain
- **Type**: Quattro AWD (All-Wheel Drive)
- **Distribution**: Variable torque distribution

### Transmission
- **Type**: 7-speed S tronic (Dual-Clutch)
- **Shift Time**: ~120ms
- **Modes**: Normal, Sport, Manual

### Wheels & Tires
- **Front**: 19" x 8.5J with 245/35 ZR19 Michelin Pilot Sport 4S
- **Rear**: 19" x 11.0J with 305/30 ZR19 Michelin Pilot Sport 4S
- **Material**: Cast Aluminum (Titanium Gray finish)

### Brakes
- **Type**: Carbon-Ceramic Composite
- **Front**: 380mm x 38mm discs, 6-piston aluminum monobloc calipers (Red)
- **Rear**: 356mm x 32mm discs, 4-piston aluminum monobloc calipers (Red)
- **Material**: Carbon-ceramic composite

### Suspension
- **Type**: Audi Magnetic Ride (Adaptive)
- **Front**: Double wishbone with adjustable magnetic dampers
- **Rear**: Double wishbone with adjustable magnetic dampers
- **Ride Height**: Adjustable (105-125mm)

### Fuel Tank
- **Capacity**: 73 liters
- **Material**: Aluminum
- **Consumption**: ~12.6 L/100km (combined)

### Performance
- **0-100 km/h**: 3.1 seconds
- **0-200 km/h**: 9.1 seconds
- **Top Speed**: 331 km/h
- **Weight**: 1,595 kg (dry)

##  File Structure

```
Module02/exercise01/
├── IPart.hpp              # Interface for all parts
│
├── parts/
│   ├── Engine.hpp/cpp     # Engine implementation
│   ├── Wheel.hpp/cpp      # Wheel implementation
│   ├── Brake.hpp/cpp      # Brake implementation
│   ├── Transmission.hpp/cpp  # Transmission implementation
│   ├── Suspension.hpp/cpp    # Suspension implementation
│   └── FuelTank.hpp/cpp      # Fuel tank implementation
│
├── Car.hpp/cpp            # Car class (manages all parts with unique_ptr)
├── main.cpp               # Demonstration program
├── Makefile               # Build system
└── README.md              # This file
```

##  Building & Running

### Prerequisites
- C++ compiler with C++14 support (g++, clang++)
- Make

### Build
```bash
make
```

### Run
```bash
make run
```

### Clean
```bash
make clean    # Remove object files
make fclean   # Remove object files and executable
make re       # Rebuild from scratch
```

##  Key Features

### 1. Smart Pointers (unique_ptr)
```cpp
// No manual delete needed!
std::unique_ptr<Engine> engine_;
std::vector<std::unique_ptr<Wheel>> wheels_;

// Automatic memory management
engine_ = std::make_unique<Engine>(...);
// When Car is destroyed, all parts are automatically deleted!
```

### 2. IPart Interface (Polymorphism)
```cpp
// All parts implement IPart
class Engine : public IPart { ... };
class Wheel : public IPart { ... };
class Brake : public IPart { ... };

// Can treat all parts uniformly
for (auto& part : allParts) {
    part->print();     // Polymorphic call
    part->inspect();   // Polymorphic call
}
```

### 3. Composition (HAS-A Relationship)
```cpp
class Car {
    // Car HAS-A Engine
    std::unique_ptr<Engine> engine_;
    
    // Car HAS-A collection of Wheels
    std::vector<std::unique_ptr<Wheel>> wheels_;
    
    // etc...
};
```

### 4. Orthodox Canonical Form
All classes implement:
- Default constructor
- Parameterized constructor
- Copy constructor
- Copy assignment operator
- Destructor

##  Demonstration Features

The program demonstrates:

1. **Car Creation**: Building a complete Audi R8 V10 Performance with all parts
2. **Parts Inspection**: Inspecting all parts through IPart interface
3. **Normal Driving**: Accelerating, braking, driving
4. **Sport Mode**: High-performance driving with manual gear shifts
5. **Track Mode**: Maximum performance with optimized suspension
6. **Part-Specific Features**: Engine revving, transmission shifting, etc.
7. **Refueling**: Fuel tank management
8. **Memory Management**: Automatic cleanup with smart pointers

##  OOP Concepts Demonstrated

-  **Abstraction**: IPart interface
-  **Encapsulation**: Private members, getters/setters
-  **Inheritance**: All parts inherit from IPart
-  **Polymorphism**: Virtual functions, runtime polymorphism
-  **Composition**: Car contains parts
-  **Smart Pointers**: Automatic memory management
-  **RAII**: Resource management
-  **Orthodox Canonical Form**: All classes follow the form

##  Benefits of Smart Pointers

1. **No Memory Leaks**: Automatic cleanup when objects go out of scope
2. **No Dangling Pointers**: unique_ptr ensures exclusive ownership
3. **Exception Safe**: Resources cleaned up even if exceptions occur
4. **Clear Ownership**: unique_ptr makes ownership explicit
5. **Modern C++**: Following C++11/14/17 best practices

##  Notes

- This project uses **unique_ptr** instead of raw pointers for automatic memory management
- The Car class **cannot be copied** (copy constructor/assignment deleted) because unique_ptr is non-copyable
- All parts are created using `std::make_unique<T>(...)` (C++14)
- The project requires **C++14** or later for `std::make_unique`