/*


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
#include <unordered_map>
#include <numeric>
#include <set>
#include <complex>
#include <cmath>
#include <regex>
#include <queue>
#include <array>


using namespace std;


// store the coordinate a x + 1000y
// -> dont have to store two points and can easily compute the solution
struct point {
    int coordinate;
    char tile;
};


vector<char> get_neighbours(map<int, char> tile_map, int idx,int rows, int cols){
    vector<char> neighbours = {'#', '#', '#', '#'};

    // 1D to 2D
    int row = idx / cols;
    int col = idx % cols;
    
    if (row-1 >= 0) {neighbours[0] = tile_map[idx-cols];}
    if (col+1 < cols) {neighbours[1] = tile_map[idx+1];}
    if (row+1<rows) {neighbours[2] = tile_map[idx+cols];}
    if (col-1 > -1) {neighbours[3] = tile_map[idx-1];}
    // TODO: Return neighbours
    return neighbours;
}

vector<bool> get_blocked(vector<char> neighbours){
    vector<bool> blocked = {false, false, false, false};
    
    if (ranges::contains(array{'-', 'L', 'J', '#'}, neighbours[0])) {blocked[0] = true;}
    if (ranges::contains(array{'|', 'L', 'F', '#'}, neighbours[1])) {blocked[1] = true;}
    if (ranges::contains(array{'-', 'F', '7', '#'}, neighbours[2])) {blocked[2] = true;}
    if (ranges::contains(array{'|', '7', 'J', '#'}, neighbours[3])) {blocked[3] = true;}
    
    return blocked;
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
    string line, marker;
    long long int silver_count = 0;
    map<char, int> tile_costs = {{'|', 2},
                                {'-', 3},
                                {'F', 5},
                                {'7', 7},
                                {'L', 11},
                                {'J', 13},
                                {'.', 0},
                                {'#', 0}};
    map<int, char> tile_costs_inv = {{2, '|'},
                                {3, '-'},
                                {5, 'F'},
                                {7, '7'},
                                {11, 'L'},
                                {13, 'J'},
                                {0, '.'},
                                {-1, '#'}};

    int ii = 0;
    int cols;
    map<int, char> tile_map;
    while (f >> line) {
        cols = line.size();
        for (size_t jj = 0; jj < line.size(); jj++) {
            int idx = ii * cols + jj;
            tile_map[idx] = line[jj];
        }
        ii++;
    }
    set<int> resolved = {};
    
    int rows = ii;
    bool change = true;
    int top_left     = 0;
    int top_right    = cols - 1;
    int bottom_left  = (rows - 1) * cols;
    int bottom_right = rows * cols - 1;

    cout << rows << " " << cols << " " << top_left << " " << top_right << " "  << bottom_left << " "  << bottom_right << " "  << endl;
    while (change) {
        change = false;
        for (auto& [idx, tile] : tile_map){
            // Skip already assigned tiles
            if (resolved.contains(idx) || tile != '.'){continue;}
            
            vector<char> neighbours = get_neighbours(tile_map, idx, rows, cols);
            vector<bool> blocked = get_blocked(neighbours);

            vector<bool> connections = {
                                {ranges::contains(array{'7', 'F', '|'}, neighbours[0])},
                                {ranges::contains(array{'J', '7', '-'}, neighbours[1])},
                                {ranges::contains(array{'J', 'L', '|'}, neighbours[2])}, 
                                {ranges::contains(array{'L', 'F', '-'}, neighbours[3])},
            };

            if (blocked[0] && blocked[1]) {tile = '7'; resolved.insert(idx); change = true; continue;}
            if (blocked[1] && blocked[2]) {tile = 'J'; resolved.insert(idx); change = true; continue;}
            if (blocked[2] && blocked[3]) {tile = 'L'; resolved.insert(idx); change = true; continue;}
            if (blocked[3] && blocked[0]) {tile = 'F'; resolved.insert(idx); change = true; continue;}
            if ((blocked[0] && blocked[2]) || (connections[1] && connections[3]) ){
                tile = '-';
                resolved.insert(idx);
                change = true; continue;
            }
            if ((blocked[1] && blocked[3]) || (connections[0] && connections[2])){
                tile = '|';
                resolved.insert(idx);
                change = true; continue;
            }
            if (connections[0] && connections[1]) {
                tile = 'L';
                resolved.insert(idx);
                change = true; continue;
                
            }
            if (connections[1] && connections[2]) {
                tile = 'F';
                resolved.insert(idx);
                change = true; continue;
                
            }
            if (connections[2] && connections[3]) {
                tile = '7';
                resolved.insert(idx);
                change = true; continue;
                
            }
            if (connections[3] && connections[0]) {
                tile = 'J';
                resolved.insert(idx);
                change = true; continue;
                
            }
        }
    }
    int row, col;
    for (auto& [idx, tile] : tile_map){
        row = idx / cols;
        col = idx % cols;
        silver_count += (row+1 + 1000*col)*tile_costs[tile];
    }
    
    for (size_t ii=0; ii <rows; ii++){
        for (size_t jj = 0; jj < cols; jj++) {
            int idx = ii * cols + jj;
            cout << tile_map[idx];
        }
        cout << endl;
    }

    // GOld
    f.clear();
    f.seekg(0);
    while (f >> line) {
        continue;
    } 
    int gold_count = 0;

    //cout << "Correct: " << min << '\n';
    std::cout << "Silver: " << silver_count << '\n';
    std::cout << "Gold: " << gold_count << '\n';
    f.close();

    return 0;
}
