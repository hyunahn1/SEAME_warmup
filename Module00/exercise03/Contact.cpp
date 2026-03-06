/**
 * @file Contact.cpp
 * @brief Contact class implementation
 */

#include "Contact.hpp"

// Constructor - Initialize bookmark status to false
Contact::Contact() : _is_bookmarked(false) {}

// Destructor
Contact::~Contact() {}

// Setter methods
void Contact::set_name(std::string n) { _name = n; }
void Contact::set_phone(std::string p) { _phone_number = p; }
void Contact::set_nickname(std::string n) { _nickname = n; }
void Contact::set_bookmark(bool b) { _is_bookmarked = b; }

/**
 * @brief Toggles the bookmark status and displays the result
 */
void Contact::toggle_bookmark() {
    _is_bookmarked = !_is_bookmarked;
    std::cout << "Bookmark status changed to: " << (_is_bookmarked ? "ON" : "OFF") << std::endl;
}

// Getter methods
std::string Contact::get_name() const { return _name; }
std::string Contact::get_phone() const { return _phone_number; }
std::string Contact::get_nickname() const { return _nickname; }
bool        Contact::is_bookmarked() const { return _is_bookmarked; }
