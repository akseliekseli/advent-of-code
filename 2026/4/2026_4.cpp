/*
    First idea was discrete Fourier transformation
    -> Didn't get that to work
   
    Then found true and trusted https://regex101.com/ and did some regex

    Did an implementation where I created lists to check that every
    pattern_len apart color is the same
    -> Didn't work for the part 2, since too slow

    Then optimized the initial pattern_len approach to constructing a "trial" solution and checking
    if that satisfies the condition
    -> Worked for both.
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


using namespace std;

// not used
int check_pattern (string line, int ii) {
    smatch m;
    regex pattern("(.{" + to_string(ii) + "})\\1+(.*)");
    int ok = 0;
    if (regex_match(line, m, pattern)) {
        string repeated = m[1].str();  // "abc"
        string trailing = m[2].str();  // "ab"
        if (repeated.starts_with(trailing)) {
            //cout <<repeated << '\n';
            ok = 1;
        }
    }
    return ok;
}

// not used
int check_only_letter_and_wildcard (string s, char l){
    smatch m; 
    regex pattern("["+string(1,l)+"\?]+");
    if (regex_match(s, m, pattern)){
        return 1;
    }
    else {
        return 0;
    }
}

int find_smallest(string line){
    string seq = "";
    int count = line.size();
    for (size_t pattern_len=1; pattern_len<line.size(); ++pattern_len){
    
        string seq = "";
        for (size_t ii=0; ii<pattern_len; ++ii){
            seq = seq+"?";
        }
        bool breaked = false;
        for (size_t ii=0; ii<line.size(); ++ii){
            char curr = line[ii];
            if (curr=='?') {
                continue;
            }
            if (seq[ii % pattern_len] == '?') {
                seq[ii%pattern_len] = curr;
            }
            else if (seq[ii % pattern_len] != curr) {
                breaked = true;
                break;
            }
        }

        if (!breaked){
            count = pattern_len;
            break;
        }
    }
    return count;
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
    while (f >> line) {
        silver_count += find_smallest(line);
    }
    
    f.clear();
    f.seekg(0);
        
    // Gold
    string l;
    line = "";
    while (f >> l) {
        //cout << "\nLine: " << line << '\n';
        line += l;
    }
    int gold_count = find_smallest(line);
    
    //cout << "Correct: " << min << '\n';
    std::cout << "Silver: " << silver_count << '\n';
    std::cout << "Gold: " << gold_count << '\n';
    f.close();

    return 0;
}
