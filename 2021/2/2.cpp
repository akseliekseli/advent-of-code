#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // for std::copy
                     //
using namespace std;


int main(int argc, char* argv[]) {

    // Open the text file for reading
    std::ifstream f(std::string(argv[1]) + ".txt");
    if (argc < 2) {
        std::cerr << "Give eithere input or example";
        return 1;
    }

    // Check if the file was opened successfully
    if (!f.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
    }

    // Silver
    string instruction;
    int value;
    vector<int> nums = {};
    vector<string> instructions = {};
    vector<int> position = {0, 0};

    while (f >> instruction >> value) {
        if (instruction == "up") {
            position[1] -= value;
        } else if (instruction == "down") {
            position[1] += value;
        } else if (instruction == "forward") {
            position[0] += value;
        }
    }
    
    int silver_count = position[0] * position[1];

    // Gold
    nums = {};
    instructions = {};
    position = {0, 0, 0};

    f.clear();
    f.seekg(0);

    while (f >> instruction >> value) {
        if (instruction == "up") {
            position[2] -= value;
        } else if (instruction == "down") {
            position[2] += value;
        } else if (instruction == "forward") {
            position[0] += value;
            position[1] += value*position[2];
        }
    }
    
    
    int gold_count = position[0] * position[1];
    
    std::cout << silver_count << '\n';
    std::cout << gold_count << '\n';
    f.close();
    return 0;
}
