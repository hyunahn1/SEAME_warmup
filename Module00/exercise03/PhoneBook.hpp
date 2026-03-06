/**
 * @file PhoneBook.hpp
 * @brief PhoneBook class header - Manages a collection of contacts
 */

#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <cstdlib>
#include "Contact.hpp"

/**
 * @class PhoneBook
 * @brief Manages contacts with add, search, remove, and bookmark features
 */
class PhoneBook
{
    private:
        std::vector<Contact> _contacts;  ///< Vector storing all contacts
        
        /**
         * @brief Truncates string to 10 characters max
         * @param str Input string
         * @return Truncated string (with '.' if > 10 chars)
         */
        std::string _truncate(std::string str);
        
        /**
         * @brief Checks if phone number is unique
         * @param phone Phone number to check
         * @return true if unique, false if duplicate
         */
        bool        _is_unique(std::string phone);

    public:
        PhoneBook();   ///< Constructor
        ~PhoneBook();  ///< Destructor

        /**
         * @brief Adds a new contact to phonebook
         */
        void add_contact();
        
        /**
         * @brief Searches and displays contact list
         */
        void search_contact();
        
        /**
         * @brief Removes a contact by index or phone number
         */
        void remove_contact();
        
        /**
         * @brief Lists all bookmarked contacts
         */
        void list_bookmarks();
};
