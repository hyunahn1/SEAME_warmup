/**
 * @file main.cpp
 * @brief Old PhoneBook application - Command line interface
 * 
 * Available commands:
 * - ADD: Add new contact
 * - SEARCH: Search and view contacts
 * - REMOVE: Remove contact by index or phone
 * - BOOKMARK: List bookmarked contacts
 * - EXIT: Quit program
 */

#include "PhoneBook.hpp"

/**
 * @brief Main function - Entry point for PhoneBook application
 * @return 0 on success
 */
int main(void)
{
    PhoneBook   phonebook;
    std::string cmd;

    // Display welcome message
    std::cout << "=== OLD PHONEBOOK ===" << std::endl;
    std::cout << "Commands: ADD, SEARCH, REMOVE, BOOKMARK, EXIT" << std::endl;

    // Main command loop
    while (true)
    {
        std::cout << "> ";
        if (!std::getline(std::cin, cmd))
        {
            // Handle EOF (Ctrl+D)
            std::cout << "\nEOF received. Exiting." << std::endl;
            break;
        }

        // Process commands
        if (cmd == "ADD")
            phonebook.add_contact();
        else if (cmd == "SEARCH")
            phonebook.search_contact();
        else if (cmd == "REMOVE")
            phonebook.remove_contact();
        else if (cmd == "BOOKMARK")
            phonebook.list_bookmarks();
        else if (cmd == "EXIT")
        {
            std::cout << "Goodbye!" << std::endl;
            break;
        }
        else
            std::cout << "Invalid Command" << std::endl;
    }
    return (0);
}
