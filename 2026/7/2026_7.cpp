/*
 
   Solving with Linear programming, using z3 package to solve

   The idea is that each row of data is added as a linear contraint to the model 
   and then z3 is used to solve the system of equations.
   
   The silver was way easier to find the solution, for gold there were bugs i needed to
   fix to get the correct solution.

   Bugs I had:
   - Some points have non-integer solutions -> needed to use real numbers for the model
   - There are multiple instructions for the same point
   - z3 does some rounding when i had the middle point with division -> need to use the 2* ... format
 
 */ 



#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // for std::copy
#include <cassert>
#include <map>
#include <sstream>
#include <regex>
#include <z3++.h>
#include <set>
#include <cmath>


using namespace std;

struct idx_str {
    int idx;
    vector<vector<string>> str_vecs;
};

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
    int rows = 0;
    int silver_count;

    map<string, idx_str> instruction_idx_str = {};

    set<string> instructions = {};
    set<string> references = {};
    
    // Go through the rows and add to the map.
    // All the possible points are added to references and 
    // only the points the row describes are added to instructions
    // -> if there are points that are only in the right side of equations, we 
    // populate these indices after.
    while (getline(f, line)) {
        stringstream ss(line);
        string word;
        // split based on whitespace
        vector<string> v; 
        while (ss >> word) {
            v.push_back(word);
        }
        if (v.empty()) {
            continue;
        }

        if (v.size() == 5 && v[3] == "from") {
            references.insert(v[4]);
        } else if (v.size() == 6 &&
                   v[2] == "between" && v[4] == "and") {
            references.insert(v[3]);
            references.insert(v[5]);
        }

        idx_str in {rows, {v}};

        // Check if new point or adding to the instruction rows
        if (instruction_idx_str.count(v[0])){
            instruction_idx_str[v[0]].str_vecs.push_back(v);
        }
        else {
            instruction_idx_str[v[0]] = in;
            instructions.insert(v[0]);
        }
        rows++;
    }
    
    // Add empty to handle G is +0,-0 from H only reference points
    for (const auto& point : references) {
        if (instruction_idx_str.try_emplace(point, idx_str{rows, {}}).second) {
            ++rows;
        }
    }
    
    z3::context ctx;
    z3::solver solver(ctx);

    std::vector<z3::expr> x;
    std::vector<z3::expr> y;
  
    // Fix the indices so that row number is flexible.
    // Populate variables for the linear model
    int idx = 0;
    for (auto& [key, val] : instruction_idx_str){
        val.idx = idx;
        x.push_back(ctx.real_const(("x_" + std::to_string(val.idx)).c_str()));
        y.push_back(ctx.real_const(("y_" + std::to_string(val.idx)).c_str()));
        ++idx;
    }


    /*
    
    Go through the instructions and add the rows to equations
    */
    string str;
    vector<string> v;
    for (auto const& [key, val] : instruction_idx_str){

        for(auto str_vec : val.str_vecs) {
            
            regex del(",");
            vector<int> xy = {};
            vector<int> dxy = {};
            
            v = str_vec;
            if (v.size() == 0){
                continue;
            }
            else if (v[2] == "at" && v.size()==4){
                assert(v.size() == 4);
                str = v[3];
                sregex_token_iterator it(str.begin(), str.end(), del, -1);
                sregex_token_iterator end;
                while (it != end) {
                    xy.push_back(stoi(*it));
                    ++it;
                }
                assert(xy.size() == 2);
                solver.add(x[val.idx] == xy[0]);
                solver.add(y[val.idx] == xy[1]);
            }
            else if (v[3] == "from" && v.size() == 5) {
                assert(v.size() == 5);
                str = v[2];
                
                sregex_token_iterator it(str.begin(), str.end(), del, -1);
                sregex_token_iterator end;
                while (it != end) {
                    dxy.push_back(std::stoi(it->str()));
                    ++it;
                }
                assert(dxy.size() == 2);
                int idx_prev = instruction_idx_str[v[4]].idx;

                solver.add(x[val.idx] == x[idx_prev] + dxy[0]);
                solver.add(y[val.idx] == y[idx_prev] + dxy[1]);
            }
            else if (v[2] == "between" && v[4] == "and" && v.size() == 6) {
                assert(v.size() == 6);
                int a = instruction_idx_str.at(v[3]).idx;
                int b = instruction_idx_str.at(v[5]).idx;

                solver.add(2*x[val.idx] == (x[a] + x[b]));
                solver.add(2*y[val.idx] == (y[a] + y[b]));
            }
        }
    }

    

    /* Silver and Gold
    */
    
    z3::check_result result = solver.check();
    const auto model = solver.get_model();
    const int shovel = instruction_idx_str.at("SHOVEL").idx;
    const int gold = instruction_idx_str.at("X").idx;

    // Didnt know how to remove decimal points :DD
    std::cout << "SHOVEL: " << model.eval(x.at(shovel)) << ','
              << model.eval(y.at(shovel)) << '\n';
    std::cout << "X: " << model.eval(x.at(gold)) << ','
              << model.eval(y.at(gold)) << '\n';

    f.close();
    return 0;
}
