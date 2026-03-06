/**
 * @file Contact.hpp
 * @brief Contact class header - Represents a single contact entry
 */

#pragma once

#include <string>
#include <iostream>

/**
 * @class Contact
 * @brief Represents a single contact with name, phone, nickname, and bookmark status
 */
class Contact
{
    private:
        std::string _name;           ///< Contact's name
        std::string _phone_number;   ///< Contact's phone number (digits only)
        std::string _nickname;       ///< Contact's nickname
        bool        _is_bookmarked;  ///< Bookmark status

    public:
        Contact();   ///< Constructor
        ~Contact();  ///< Destructor

        // Setters
        void set_name(std::string n);      ///< Set contact name
        void set_phone(std::string p);     ///< Set phone number
        void set_nickname(std::string n);  ///< Set nickname
        void set_bookmark(bool b);         ///< Set bookmark status
        
        /**
         * @brief Toggles bookmark status (on/off)
         */
        void toggle_bookmark();

        // Getters
        std::string get_name() const;       ///< Get contact name
        std::string get_phone() const;      ///< Get phone number
        std::string get_nickname() const;   ///< Get nickname
        bool        is_bookmarked() const;  ///< Check if bookmarked
};
