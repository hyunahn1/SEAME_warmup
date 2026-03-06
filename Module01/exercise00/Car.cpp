/**
 * @file Car.cpp
 * @brief Car class implementation - Orthodox Canonical Form
 */

 #include "Car.hpp"

 // Default constructor
 Car::Car() : name("Unknown"), speed(0) {
     std::cout << "Car default constructor called" << std::endl;
 }
 
 // Copy constructor
 Car::Car(const Car& other) : name(other.name), speed(other.speed) {
     std::cout << "Car copy constructor called" << std::endl;
 }
 
 // Copy assignment operator
 Car& Car::operator=(const Car& other) {
     std::cout << "Car copy assignment operator called" << std::endl;
     // Check for self-assignment
     if (this != &other) { 
         name = other.name;
         speed = other.speed;
     }
     return *this;
 }
 
 // Destructor
 Car::~Car() {
     std::cout << "Car destructor called for " << name << std::endl;
 }
 
 // Setter: Set car name
 void Car::setName(std::string n) {
     name = n;
 }
 
 // Setter: Set car speed
 void Car::setSpeed(int s) {
     speed = s;
 }
 
 // Getter: Get car name
 std::string Car::getName() const {
     return name;
 }
 
 // Getter: Get car speed
 int Car::getSpeed() const {
     return speed;
 }
 
 // Display car information
 void Car::display() const {
     std::cout << "Car: " << name << " | Speed: " << speed << " km/h" << std::endl;
 }
 