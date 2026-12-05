/*

   First one is a bruteforce, since input was small.

   Second one is a standard bfs. 

   Parsing took a long time, not so familiar yet with C++

 */ 

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // for std::copy
#include <cassert>
#include <map>
#include <list>
#include <unordered_set>
#include <numeric>
#include <set>
#include <complex>
#include <cmath>
#include <regex>
#include <queue>


using namespace std;


// Function to convert decimal to octal
int to_octal(int n)
{
    if (n == 0)
    {
        return 0;
    }
    int octalNum[100];
    int i = 0;
    while (n > 0)
    {
        // Store the remainder as an octal digit
        octalNum[i++] = n % 8;

        // Reduce the number
        n /= 8;
    }
    string oc = "";
    // Print digits in reverse order
    for (int j = i - 1; j >= 0; j--){
        oc += to_string(octalNum[j]);
    }
    return stoi(oc);
}


int apply_button(string button, int num){
    string A;
    string B;
    string num_str = to_string(num);
    if (button == "oct"){
        num = to_octal(num);
    }
    else if (button =="bksp") {
        if (num_str.size() == 1) {num = 0;}
        else if (num_str.size() == 2) {num = num_str[0] - '0';}
        else {num = stoi(num_str.substr(0, num_str.size()-2));}
    }
    else if (button.find('*') != string::npos) {
        A = button.substr(1, button.size()-1);
        num *= stoi(A);
    }
    else if (button.find('/') != string::npos) {
        A = button.substr(1, button.size()-1);
        num = floor(num / stoi(A));
    }
    else if (const auto idx = button.find("->"); idx != std::string::npos) {
        A = button.substr(0, idx);
        B = button.substr(idx + 2);
    
        if (num_str == "0") {
            num = std::stoi(B);
            return num;
        }
    
        if (!A.empty()) {
            std::size_t pos = 0;
            while ((pos = num_str.find(A, pos)) != std::string::npos) {
                num_str.replace(pos, A.size(), B);
                pos += B.size();
            }
        }
        num = std::stoi(num_str);
    }
    else {
        A = button;
        if (num_str == "0"){num = stoi(A);}
        else {
            num_str = num_str + A;    
            num = stoi(num_str);
        }
    }
    return num;
}


int bfs(vector<string> buttons, int start)
{
    // Construct a queue of numbers currently in and 
    // Visited 
    queue<int> q;
    set<int> visited = {};
    q.push(start);
    while (!q.empty()) {

        // Take the next from queue
        int curr = q.front();
        q.pop();
        // Loop through the buttons
        for (string button : buttons ) {
            
            int value = apply_button(button, curr);
            
            // Add new to queue and visited if up to 4 numbers and not visited
            if ((visited.find(value) == visited.end()) && (value < 10000)){
                visited.insert(value);
                q.push(value);
            }
        }
    }
    int result = 0;
    for (int i : visited) {
        result += i;
    }
    return result;
}


int main(int argc, char* argv[]) {

    // Open the text file for reading
    std::ifstream f(std::string(argv[1]) + ".txt");
    if (argc < 2) {
        std::cerr << "Give either input or example";
        return 1;
    }

    // Check if the file was opened successfully
    if (!f.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
    }

    // Silver
    string line;
    int silver_count = 0;
    vector<string> buttons;

    // Why does this iterate the [] instead of the line if one line input???
    while (f >> line) {
        // add three times so can get multiple same button presses to the brute-force
        buttons.push_back(line.substr(1, line.size()-2));
        buttons.push_back(line.substr(1, line.size()-2));
        buttons.push_back(line.substr(1, line.size()-2));
    }
    
    // bruteforce all 3 button combinations
    int a;
    int b;
    set<int> unique_numbers = {0};
    for (string but1 : buttons){
        a = apply_button(but1, 0);
        unique_numbers.insert(a);
        for (string but2 : buttons){
            b = apply_button(but2, a);
            unique_numbers.insert(b);
            for (string but3 : buttons){
                unique_numbers.insert(apply_button(but3, b));
            }
        }
    }
    for (int i : unique_numbers) {
        silver_count += i;
    }


    // GOld
    f.clear();
    f.seekg(0);
    buttons = {};
    while (f >> line) {
        buttons.push_back(line.substr(1, line.size()-2));
    } 
    int gold_count = bfs(buttons, 0);

    //cout << "Correct: " << min << '\n';
    std::cout << "Silver: " << silver_count << '\n';
    std::cout << "Gold: " << gold_count << '\n';
    f.close();

    return 0;
}
