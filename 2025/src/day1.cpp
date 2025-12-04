
#include <iostream>
#include <fstream>
#include <string>

const std::string DATA_FILE = "data/day1.txt";

std::pair<bool, int> processLine(std::string line) {
    bool left;
    if (line[0] == 'L')
        left = true;
    else
        left = false;
    int value = std::stoi(line.substr(1), nullptr);
    return {left, value};
}

void day1() {
    std::cout << "=====================" << std::endl;
    std::cout << "Running Day 1" << std::endl;

    int password = 0;
    int dial = 50;

    std::ifstream dataFile(DATA_FILE);

    if (!dataFile.is_open()) {
        std::cerr << "Error: Could not open file " << DATA_FILE << std::endl;
        return;       
    }

    std::string line;
    while (std::getline(dataFile, line)) {
        auto lineValue = processLine(line);
        if (lineValue.first) {
            dial = dial - lineValue.second;
        }
        else {
            dial = dial + lineValue.second;
        }
        dial = dial + 100;
        dial = dial % 100;
        if (dial == 0)
            password++;
    }

    dataFile.close();

    std::cout << "Password is " << password << std::endl;
    std::cout << "=====================" << std::endl;
    std::cout << std::endl;
}