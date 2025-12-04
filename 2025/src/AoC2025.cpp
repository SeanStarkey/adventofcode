/**
 * @file main.cpp
 * @brief Main entry point for the application
 * @author Your Name
 * @date 2025-01-01
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>

#include "day1.h"

/**
 * @brief Main function
 * @param argc Argument count
 * @param argv Argument vector
 * @return Exit status code
 */
int main(int argc, char *argv[])
{

    bool running = true;
    int choice = 0;

    while (running)
    {
        std::cout << "Choose a day to run (0 to exit):" << std::endl;
        std::cin >> choice;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "\nInvalid input! Please enter a number." << std::endl;
            continue;
        }

        switch (choice) {
            case 0:
                exit(0);

            case 1:
                day1();
                break;
        }
    }

    return 0;
}
