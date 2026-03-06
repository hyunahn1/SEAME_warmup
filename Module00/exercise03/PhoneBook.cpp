/**
 * @file PhoneBook.cpp
 * @brief PhoneBook class implementation
 */

#include "PhoneBook.hpp"

// Constructor
PhoneBook::PhoneBook() {}

// Destructor
PhoneBook::~PhoneBook() {}

/**
 * @brief Truncates string to 10 characters max for display
 * @param str Input string
 * @return Truncated string with '.' if longer than 10 characters
 */
std::string PhoneBook::_truncate(std::string str)
{
    if (str.length() > 10)
        return str.substr(0, 9) + ".";
    return str;
}

/**
 * @brief Checks if phone number already exists in contacts
 * @param phone Phone number to check
 * @return true if unique, false if duplicate found
 */
bool PhoneBook::_is_unique(std::string phone)
{
    for (size_t i = 0; i < _contacts.size(); i++)
    {
        if (_contacts[i].get_phone() == phone)
            return false;
    }
    return true;
}

/**
 * @brief Adds a new contact to the phonebook
 * 
 * Prompts user for name, phone number, and nickname.
 * Phone number must be digits only and unique.
 */
void PhoneBook::add_contact()
{
    Contact     new_contact;
    std::string input;

    // Get name
    std::cout << "Enter Name: ";
    if (!std::getline(std::cin, input)) return;
    new_contact.set_name(input);

    // Get phone number (digits only, must be unique)
    std::cout << "Enter Phone Number: ";
    if (!std::getline(std::cin, input)) return;
    if (input.empty() || input.find_first_not_of("0123456789") != std::string::npos)
    {
        std::cout << "Error: Phone number must contain only digits!" << std::endl;
        return;
    }
    if (!_is_unique(input))
    {
        std::cout << "Error: Phone number already exists!" << std::endl;
        return;
    }
    new_contact.set_phone(input);

    // Get nickname
    std::cout << "Enter Nickname: ";
    if (!std::getline(std::cin, input)) return;
    new_contact.set_nickname(input);

    // Add to phonebook
    _contacts.push_back(new_contact);
    std::cout << ">> Contact added successfully." << std::endl;
}

/**
 * @brief Searches and displays contact list
 * 
 * Shows all contacts in table format, then allows user to:
 * - Select a contact by index to view full details
 * - Toggle bookmark status for the selected contact
 */
void PhoneBook::search_contact()
{
    if (_contacts.empty())
    {
        std::cout << "PhoneBook is empty." << std::endl;
        return;
    }

    // Display contact list in table format
    std::cout << "|     Index|      Name|     Phone|  Nickname|" << std::endl;
    for (size_t i = 0; i < _contacts.size(); i++)
    {
        std::cout << "|" << std::setw(10) << i
                  << "|" << std::setw(10) << _truncate(_contacts[i].get_name())
                  << "|" << std::setw(10) << _truncate(_contacts[i].get_phone())
                  << "|" << std::setw(10) << _truncate(_contacts[i].get_nickname()) << "|" << std::endl;
    }

    // Get index from user
    std::cout << "Enter Index to view details: ";
    std::string index_str;
    if (!std::getline(std::cin, index_str)) return;
    
    // Validate index input
    int index = std::atoi(index_str.c_str());
    if (index_str.find_first_not_of("0123456789") != std::string::npos || index_str.empty())
        index = -1;

    // Display contact details if valid index
    if (index >= 0 && index < (int)_contacts.size())
    {
        Contact &c = _contacts[index];
        std::cout << "Name: " << c.get_name() << "\n"
                  << "Phone: " << c.get_phone() << "\n"
                  << "Nickname: " << c.get_nickname() << "\n"
                  << "Bookmarked: " << (c.is_bookmarked() ? "Yes" : "No") << std::endl;
        
        // Ask if user wants to toggle bookmark
        std::cout << "Toggle bookmark? (y/n): ";
        if (std::getline(std::cin, index_str) && (index_str == "y" || index_str == "Y"))
            c.toggle_bookmark();
    }
    else
        std::cout << "Invalid index." << std::endl;
}

/**
 * @brief Removes a contact from phonebook
 * 
 * User can remove contact by either:
 * - Index number (e.g., 0, 1, 2...)
 * - Phone number (e.g., 01012345678)
 */
void PhoneBook::remove_contact()
{
    if (_contacts.empty())
    {
        std::cout << "Nothing to remove." << std::endl;
        return;
    }
    std::cout << "Enter Index OR Phone Number to remove: ";
    std::string input;
    if (!std::getline(std::cin, input)) return;

    // Try to remove by index if input is all digits
    if (input.find_first_not_of("0123456789") == std::string::npos && !input.empty())
    {
        int idx = std::atoi(input.c_str());
        if (idx >= 0 && idx < (int)_contacts.size())
        {
            _contacts.erase(_contacts.begin() + idx);
            std::cout << ">> Removed by index." << std::endl;
            return;
        }
    }

    // Try to remove by phone number
    for (std::vector<Contact>::iterator it = _contacts.begin(); it != _contacts.end(); ++it)
    {
        if (it->get_phone() == input)
        {
            _contacts.erase(it);
            std::cout << ">> Removed by phone number." << std::endl;
            return;
        }
    }
    std::cout << "Contact not found." << std::endl;
}

/**
 * @brief Lists all bookmarked contacts
 * 
 * Displays name and phone number of all contacts
 * that have been marked as bookmarked.
 */
void PhoneBook::list_bookmarks()
{
    bool found = false;
    std::cout << "--- Bookmarked Contacts ---" << std::endl;
    
    // Loop through contacts and display bookmarked ones
    for (size_t i = 0; i < _contacts.size(); i++)
    {
        if (_contacts[i].is_bookmarked())
        {
            std::cout << "[" << i << "] " << _contacts[i].get_name() 
                      << " (" << _contacts[i].get_phone() << ")" << std::endl;
            found = true;
        }
    }
    
    if (!found) std::cout << "No bookmarks found." << std::endl;
}
