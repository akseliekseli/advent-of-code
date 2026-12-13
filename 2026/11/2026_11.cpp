/*


 */ 

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm> // for std::copy
#include <cassert>
#include <map>
#include <list>
#include <unordered_set>
#include <unordered_map>
#include <numeric>
#include <set>
#include <complex>
#include <cmath>
#include <regex>
#include <queue>

using namespace std;


vector<string> split_string(string& input)
{
    char delimiter = ' ';
    istringstream stream(input);
    vector<string> tokens;
    string token;
    while (getline(stream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

bool check_condition(char op, long long a, long long b){
    if (op == '>'){return a>b;}
    return a < b;
}

long long int compute_row(vector<string>& str, long long int acc){
    long long int b;
    if (str.size() > 5) {
        if (!check_condition(str[7][0], acc, stoll(str[8]))) {
            return acc;
        }
    }
    if (str[4] == "acc") {
        b = acc;
        acc = stoll(str[2]);}
    else {b = stoll(str[4]);}
    
    if (str[3] == "-") {b = -b;}

    return acc + b;
}

using Range = pair<long long int, long long int>;

void backtrack_addition(vector<string>& str, vector<Range>& new_ranges, Range val){
    long long int b;
    long long int lower, upper;
    if (str[4] == "acc") {
        b = stoll(str[2]);
        lower = b - val.second;
        upper = b - val.first;
    }
    else {
        b = stoll(str[4]);
        lower = val.first - b;
        upper = val.second - b;
    }
    if (str.size() <= 5) {
        new_ranges.push_back({lower, upper});
        return;
    }

    long long int cond = stoll(str[8]);
    char cond_sign = str[7][0];

    long long int og_lower = val.first;
    long long int og_upper = val.second;

    if (cond_sign == '>') {
        lower = max(lower, cond + 1);
        og_upper = min(og_upper, cond);
    }
    else if (cond_sign == '<') {
        upper = min(upper, cond - 1);
        og_lower = max(og_lower, cond);
    }

    if (lower <= upper) {
        new_ranges.push_back({lower, upper});
    }

    if (og_lower <= og_upper) {
        new_ranges.push_back({og_lower, og_upper});
    }
}

vector<Range> backtrack(vector<string>& str, vector<Range> valids){
    vector<Range> new_ranges = {};
    //set<long long int> valids = {*boundaries.begin(), *boundaries.end()};
    for (auto val : valids){
        backtrack_addition(str, new_ranges, val);
    }

    sort(new_ranges.begin(), new_ranges.end());
    cout << new_ranges.size() << endl;
    std::vector<Range> output;
    for (const auto& curr : new_ranges) {
        if (output.empty() || curr.first > output.back().second) {
            output.push_back(curr);
        } else {
            output.back().second = std::max(output.back().second, curr.second);
        }
    }
    cout << output.size() << endl;
    return output;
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
    long long int silver_count = 2026;
    // GOld
    long long int gold_count = 0;

    vector<string> line_vec;
    // read data
    vector<string> lines = {};
    while (std::getline(f, line)) {
        line_vec = split_string(line);
        lines.push_back(line);
        silver_count = compute_row(line_vec, silver_count);
    }
    
    long long int target = 2026;
    int total_steps = lines.size(); 
    int completed = 1;
    vector<Range> valid_locations = {{target, target}};
    for (auto it = lines.rbegin(); it != lines.rend(); ++it){
        line_vec = split_string(*it);
        valid_locations = backtrack(line_vec, valid_locations);
        /*
        cout << '\n' << *it << '\n';
        for (auto val : valid_locations){
            cout << val << " ";
        }
        cout << endl;
        */
        cout << "Completed: " << completed << " / " << total_steps << endl;
        completed++;
    }
    cout << "VAL localtions: ";
    for (auto val : valid_locations){
        cout << val.first << " " << val.second << " ";
    }
    cout << endl;
    long long int temp;
    for (auto val : valid_locations){

        for (long long int ii = val.first; ii<=val.second; ii++){
            temp = ii;
            for (auto it = lines.begin(); it != lines.end(); ++it){
                line_vec = split_string(*it);
                temp = compute_row(line_vec, temp);
            }
            if (temp == target) {gold_count++;}
        }
    }

    //cout << "Correct: " << min << '\n';
    std::cout << "Silver: " << silver_count << '\n';
    std::cout << "Gold: " << gold_count << '\n';
    f.close();

    return 0;
}
