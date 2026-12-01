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
    string line;
    vector<int> nums = {};

    while (f >> instruction >> value) {
        
    }
    
    int silver_count = 0;

    // Gold
    
    // set file reading pointer to first line
    f.clear();
    f.seekg(0);
    
    nums = {};
    
    while (f >> line >>) {
        
    }
    
    
    int gold_count = 0;
    
    std::cout << silver_count << '\n';
    std::cout << gold_count << '\n';
    f.close();
    return 0;
}
