/**
 * @file exercise2.cpp
 * @brief String case converter - converts string to uppercase or lowercase
 * 
 * Usage: ./convert {up|down} {string}
 * Example: ./convert up hello world -> HELLO WORLD
 */

#include <iostream>
#include <string>
#include <cctype>

/**
 * @brief Main function to convert string case
 * @param argc Argument count (minimum 3 required)
 * @param argv Argument vector: [program, command, string...]
 * @return 0 on success, 1 on error
 */
int main(int argc, char **argv)
{
    // Validate argument count
    if (argc < 3) {
        std::cerr << "Error: Invalid arguments" << std::endl;
        std::cerr << "Usage: ./convert {up|down} {string}" << std::endl;
        return 1;
    }
    
    // Concatenate all string arguments with spaces
    std::string result;
    for (int i = 2; i < argc; i++) {
        result += argv[i];
        if (i < argc - 1) {
            result += " ";
        }
    }
    
    // Process command
    std::string command = argv[1];
    if (command == "up") {
        // Convert to uppercase
        for (size_t i = 0; i < result.length(); i++) {
            result[i] = std::toupper(result[i]);
        }
    }
    else if (command == "down") {
        // Convert to lowercase
        for (size_t i = 0; i < result.length(); i++) {
            result[i] = std::tolower(result[i]);
        }
    }
    else {
        std::cerr << "Error: Unknown command '" << command << "'" << std::endl;
        std::cerr << "Use 'up' or 'down'" << std::endl;
        return 1;
    }
    
    std::cout << result << std::endl;
}

