#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // for std::copy

int main(int argc, char* argv[]) {

    // Open the text file for reading
    std::ifstream f(std::string(argv[1]) + ".txt");

    // Check if the file was opened successfully
    if (!f.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
    }

    std::istream_iterator<double> start(f), end;
    std::vector<double> data(start, end);
    std::cout << "Read " << data.size() << " numbers" << std::endl;
  
    // print the numbers to stdout
    std::cout << "numbers read in:\n";
    std::copy(data.begin(), data.end(), 
              std::ostream_iterator<double>(std::cout, " "));
    std::cout << std::endl;

    // silver
    int silver_count = 0;
    for (int ii = 1; ii<data.size(); ii++){
        if (data[ii] > data[ii-1]) {
            silver_count ++;
        }
    }
    // gold
    int gold_count = 0;
    int A = 0;
    int B = 0;
    for (int ii = 3; ii<data.size(); ii++){
        A = data[ii-1] + data[ii-2] + data[ii-3];
        B = data[ii] + data[ii-1] + data[ii-2];
        if (B > A) {
            gold_count ++;
        }
    }
    std::cout << silver_count << '\n';
    std::cout << gold_count << '\n';
    return 0;
}
