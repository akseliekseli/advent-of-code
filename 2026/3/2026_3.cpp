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
#include <numeric>
#include <set>

using namespace std;


// Rotates all rings of the matrix clockwise by one position
void rotateMatrix(std::vector<std::vector<int>>& mat, int rows, int cols)
{
    int top = 0;
    int left = 0;
    int bottom = rows;
    int right = cols;

    while (top < bottom && left < right) {

        // A ring must contain at least two rows
        // and two columns to be rotated.
        if (top + 1 == bottom ||
            left + 1 == right) {
            break;
        }

        // Store the first element of the
        // second row.
        int prev = mat[top + 1][left];

        // Move the top row one position right.
        for (int j = left; j < right; j++) {
            int curr = mat[top][j];
            mat[top][j] = prev;
            prev = curr;
        }
        top++;

        // Move the right column one position down.
        for (int i = top; i < bottom; i++) {
            int curr = mat[i][right - 1];
            mat[i][right - 1] = prev;
            prev = curr;
        }
        right--;

        // Move the bottom row one position left.
        if (top < bottom) {
            for (int j = right - 1; j >= left; j--) {
                int curr = mat[bottom - 1][j];
                mat[bottom - 1][j] = prev;
                prev = curr;
            }
        }
        bottom--;

        // Move the left column one position up.
        if (left < right) {
            for (int i = bottom - 1; i >= top; i--) {
                int curr = mat[i][left];
                mat[i][left] = prev;
                prev = curr;
            }
        }
        left++;
    }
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
    string line;
    
    std::map<int, vector<int>> row_map;
    int jj = 0;
    int row_count = 0;
    while (f >> line) {
        //std::cout << line << '\n';
        row_map[jj] = {};
        for (size_t ii = 0; ii < line.size(); ++ii) {
            if (line[ii] == '#') {
                row_map[jj].push_back(ii);
            }
        }
        jj++;
        row_count++;
    }
    
    int silver_count = 0;
    vector<int> diff;
    vector<int> row;
    vector<int> new_row;
    for (size_t jj = 0; jj < line.size(); ++jj){
        row = row_map[jj];
        while (row.size() != 0) {
            diff = row;
            std::adjacent_difference(row.begin(), row.end(), diff.begin());
            int start = diff[0];
            int idx = 0;
            for (size_t ii = 1; ii < diff.size(); ++ii) {
                idx += diff[ii];
                new_row = row_map[jj+idx];
                auto first = find(new_row.begin(), new_row.end(), start);
                auto second = find(new_row.begin(), new_row.end(), start + idx);
                if (first != new_row.end() && second != new_row.end()){
                    silver_count++;
                }
            }
            row.erase(row.begin());
        }
    }

    f.clear();
    f.seekg(0);
        
    // Gold
    
    // Transfer from the map -> 2D grid
    int rows = row_count;
    int cols = line.size();
    std::vector<std::vector<int>> arr(rows, std::vector<int>(cols));
    jj = 0;
    while (f >> line) {
        //std::cout << line << '\n';
        row_map[jj] = {};
        for (size_t ii = 0; ii < line.size(); ++ii) {
            if (line[ii] == '#') {
                row_map[jj].push_back(ii);
                arr[jj][ii] = 1;
            }
            else {
                arr[jj][ii] = 0;
            }
        }
        jj++;
    }

    

    // Go through the grid from top left -> bottom right
    // Find squares with geometry and save them to set. 
    // Check if squares are not added twice.
    int gold_count = 0;
    set<set<vector<int>>> squares;
    set<vector<int>> corners;
    for (int ii = 0; ii < rows; ii++) {
        for (int jj = 0; jj < cols; jj++) {
            //cout << arr[ii][jj] << " ";
            if (arr[ii][jj] == 1){
                for (int i = ii; i < rows; i++){
                    for (int j=jj; j < cols; j++){
                        vector<int> current = {ii, jj};
                        if ((i==ii && j==jj) || arr[i][j] == 0){
                            continue;
                        }
                        int di = i - ii; 
                        int dj = j - jj;
                        
                        // rows and columns of the other 2 corners
                        int r3 = ii + dj;
                        int c3 = jj-di;
                        int r4 = i + dj;
                        int c4 = j - di;

                        
                        if ((r4 >= rows) || ( c3 < 0)){
                            continue;
                        }
                        
                        vector<int> opposite = {r4, c4};
                        corners = {current, {i, j}, {r3, c3}, opposite };
                        auto it = squares.find(corners);
                        if (arr[r3][c3] == 1 && arr[r4][c4] == 1 && it==squares.end()){
                            gold_count++;
                            squares.insert(corners);
                        }

                    }
                }
            }

        }
    }

    /*
     *
     *  This was my first attempt that didnt work.

    cout << "Matrix before clockwise rotation:\n";

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << arr[i][j] << " ";
        }
        cout << '\n';
    }
        
    int n_rotations = row_count;
    int gold_count = 0;
    for (size_t rotation = 0; rotation < n_rotations; ++rotation) {

        vector<int> diff;
        vector<int> row;
        vector<int> new_row;

        std::map<int, vector<int>> row_map;
        for (int jj = 0; jj < rows; jj++) {
            row_map[jj] = {};
            for (size_t ii = 0; ii < cols; ++ii) {
                if (arr[jj][ii] == 1) {
                    row_map[jj].push_back(ii);
                }
            }
        }

        for (size_t jj = 0; jj < rows; ++jj){
            row = row_map[jj];
            while (row.size() != 0) {
                diff = row;
                std::adjacent_difference(row.begin(), row.end(), diff.begin());
                int start = diff[0];
                int idx = 0;
                for (size_t ii = 1; ii < diff.size(); ++ii) {
                    idx += diff[ii];
                    new_row = row_map[jj+idx];
                    auto first = find(new_row.begin(), new_row.end(), start);
                    auto second = find(new_row.begin(), new_row.end(), start + idx);
                    if (first != new_row.end() && second != new_row.end()){
                        gold_count++;
                    }
                }
                row.erase(row.begin());
            }
        }
        rotateMatrix(arr, rows, cols);
        cout << "Matrix after clockwise rotation:\n";

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << arr[i][j] << " ";
            }
            cout << '\n';
        }
    }
    */

    
    std::cout << "Silver: " << silver_count << '\n';
    std::cout << "Gold: " << gold_count << '\n';
    f.close();
    return 0;
}
