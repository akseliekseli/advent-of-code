#include <fstream>
#include <iostream>
#include <string>

int main() {

    // Open the text file for reading
    ste::ifstream f("example.txt");

    // Check if the file was opened successfully
    if (!f.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
    }

    std::string s;

    // Read each line from the file
    while (std::getline(f, s))
        std::cout << s << std::endl;

    // Close the file
    f.close();

    return 0;
}
