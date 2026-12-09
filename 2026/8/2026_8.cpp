/*
    Quite clear recursion problem.
    Needed to use pen and paper and shorter examples to 
    construct the correct recursion fuction.

    This is really messy code, I think there would be some better
    C++ way of doing this more elegantly. For example pointers
 
 */ 
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm> // for std::copy
#include <cassert>
#include <map>


using namespace std;

struct recursion_return {
    long long int last_i, seq_len, i;
};
typedef struct recursion_return recursion_return;

recursion_return recursion(recursion_return ret, int seed_len) {
    
    long long int last_i = ret.last_i;
    long long int i = ret.i;
    long long int seq_len = ret.seq_len;

    // this is the index of where i came from
    long long int new_idx = last_i - i + seq_len -1;
    
    int temp_i = 0;

    // If wanted index i is not in the lastly added sequence
    // we move to the next. 
    if (i < last_i-seq_len+1 && seq_len > 0){
        ret = recursion({last_i-seq_len, seq_len-1, i}, seed_len);
        last_i = ret.last_i;
        new_idx = ret.i;
        seq_len = ret.seq_len;
    }
    // if we are not in the seed, do again
    else if (new_idx > seed_len-1) {
        int total_length = seed_len-1;

        // Get the new sequence length. This could done with formula
        // n*(n-1)/2, but didn't think of it while solving this :D
        while (total_length < new_idx){
            temp_i++;
            total_length += temp_i;
        }

        // call the recursion loop with the next values.
        // store them to variables for returning
        seq_len = temp_i;
        last_i = total_length;
        ret = recursion({total_length, seq_len, new_idx}, seed_len);
        last_i = ret.last_i;
        new_idx = ret.i;
        seq_len = ret.seq_len;
    }

    // return the solution
    ret = {last_i, temp_i, new_idx};
    return ret;
}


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
    string line, seed;
    long long int start, length;

    // Look mom, I know how to parse data :D
    while (f >> line >> seed >> line >> line >> start >> line >> line >> length) {
        std::cout << seed << " " << start << " " << length << '\n';
    }

    string sub, str;
    str = seed;
    long long int ii = 0;
    while (str.size() < start + length ){
        sub = str.substr(ii, ii+1);
        reverse(sub.begin(), sub.end());
        str += sub;
        ii++;
    }
    string silver = str.substr(start-1, length);

    // Gold
    
    // Cast to long int so that the number doesnt overflow
    start = (long long int)start+100000000000000; 
    str = seed;

    string gold = "";
    map<char, vector<int>> charmap;
    for (int i = 0; i < seed.size(); i++) {
        charmap[seed[i]] = {i};
    }
    
    // compute how long the final string needs to be and
    // compute the final sequence length
    long long int total_length = seed.size();
    int seq_len = 0;
    map<int, long long int> total_lengths_per_i;
    while (total_length < start + length){
        total_length += seq_len;
        total_lengths_per_i[seq_len] = total_length;
        seq_len++;
    }
    seq_len = seq_len-1;
    
    /*
     I have a map for each character in the seed. 
     I loop all the indices of the desired output and see
     with recursion where they map to. 

     Then this map is used to construct the final string
    */
    int index_in_seed;
    recursion_return r;
    map<int, vector<int>> seed_to_output_map;
    for (int ii = 0; ii < length; ++ii){
        r = recursion({total_length-1, seq_len, start-1+ii}, seed.size());
        seed_to_output_map[r.i].push_back(ii);
        cout << "RESULT: Index: " << ii << " char in seed index " << r.i << endl; 
    }
    

    // initializing the string :D
    for (size_t i = 0; i < length; i++) {
        gold += "x";
    }

    // Construct the final string
    for (auto const& [key, val]: seed_to_output_map){
        for (auto v : val) {
            gold[v] = seed[key];
        }
    }

    std::cout << "Silver: " << silver << '\n';
    std::cout << "Gold: " << gold << '\n';
    f.close();
    return 0;
}
