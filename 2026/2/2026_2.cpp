/*
 
   Today we learned that using "" and '' is not interchangeable in C++...
   Spent a lot of time creating the map for the color distances, because
   I was using "" around the chars and the error messages are not clear on 
   this. 

   The tasks themselves were quick to do after this was solved.
 
 */ 



#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // for std::copy
#include <cassert>
#include <map>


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
    
    std::map<char, int> colors{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

    while (f >> line) {
        std::cout << line << '\n';
    }

    int a = 0;
    int b = 0;
    int silver_count = colors[line[0]];
    // handle starting from r
    if (silver_count == 0){
        silver_count = 6;
    }
    for (size_t ii = 1; ii < line.size(); ++ii) {
        
        a = colors[line[ii-1]];
        b = colors[line[ii]];

        //std::cout << a << b << '\n';
        
        if (a > b) {
            silver_count += 5-a + b +1;
        }
        else if (a == b) {
            silver_count += 6;
        }
        else {
            silver_count += b - a;
        }

    }
    

    /* Gold
     We just reorder the string so that first we take r and then
     from the end of the color order 
    */

    // count the number of each color in the instructions
    std::map<char, int> new_counts{{'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0}};
    for (size_t ii = 0; ii < line.size(); ++ii) {
        new_counts[line[ii]] += 1;
    }

    
    // construct the reordered counts. 
    // Ugly AF but it works.
    line = "";
    line.insert(line.size(), new_counts['r'], 'r');
    line.insert(line.size(), new_counts['v'], 'v');
    line.insert(line.size(), new_counts['b'], 'b');
    line.insert(line.size(), new_counts['g'], 'g');
    line.insert(line.size(), new_counts['y'], 'y');
    line.insert(line.size(), new_counts['o'], 'o');
    
    cout << line << '\n';

    int gold_count = colors[line[0]];
    // handle starting from r
    if (gold_count == 0){
        gold_count = 6;
    }
    for (size_t ii = 1; ii < line.size(); ++ii) {
        
        a = colors[line[ii-1]];
        b = colors[line[ii]];

        //std::cout << a << b << '\n';
        
        if (a > b) {
            gold_count += 5-a + b +1;
        }
        else if (a == b) {
            gold_count += 6;
        }
        else {
            gold_count += b - a;
        }

    }
    
    std::cout << "Silver: " << silver_count << '\n';
    std::cout << "Gold: " << gold_count << '\n';
    f.close();
    return 0;
}
