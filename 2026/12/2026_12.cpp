/*


 */ 

#include <fstream>
#include <iostream>
#include <string>
#include <climits>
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




void dijkstra(vector<int>& dist, vector<vector<vector<int>>> &adj, int src){
    using P = pair<int, int>;
    priority_queue<P, vector<P>, greater<P>> pq;
    
    // Distance from source to itself is 0
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty())
    {
        auto [d, u] = pq.top();
        pq.pop();
        // Skip outdated entries
        if (d > dist[u]){
            continue;
        }
        // Traverse adjacent vertices
        for (const auto &x : adj[u])
        {
            int v = x[0];
            int weight = x[1];
    
            // Update distance if a shorter path is found
            if (dist[v] > d + weight)
            {
                dist[v] = d + weight;
                pq.push({dist[v], v});
            }
        }
    }
}



vector<int> grid_loop(vector<string> lines){
    // construct adjacency list
    int rows = lines.size();
    int cols = lines[0].size();
    int V = rows * cols;
    
    vector<vector<vector<int>>> adj(V);
    
    for (int ii = 0; ii < rows; ii++) {
        for (int jj = 0; jj < cols; jj++) {
            if (lines[ii][jj] == '#') continue;
            int idx = ii * cols + jj;
            if (ii > 0 && lines[ii-1][jj] != '#')
                adj[idx].push_back({idx - cols, 1});
            if (ii < rows-1 && lines[ii+1][jj] != '#')
                adj[idx].push_back({idx + cols, 1});
            if (jj > 0 && lines[ii][jj-1] != '#')
                adj[idx].push_back({idx - 1, 1});
            if (jj < cols-1 && lines[ii][jj+1] != '#')
                adj[idx].push_back({idx + 1, 1});
        }
    }

    vector<int> dist(V, INT_MAX);

    vector<int> shortest_d = {};

    // int division is floor so 5/2 gives us 2 -> correct index when starting from 0
    // NOTE: we assume, that every map has uneven num of rows and cols
    vector<int> corners = {cols/2, (rows/2)*cols, (rows/2)*cols + cols-1, (cols-1)*rows + cols/2};
    for(auto start : corners) {
        vector<int> dist(V, INT_MAX);
        dijkstra(dist, adj, start);
        //cout << "Dist from " << start << " to "<<endl;
        for (auto corner : corners){
            //cout << corner << " " <<dist[corner] << endl;
            shortest_d.push_back(dist[corner]);
        }
    }
    // N<->E, N<->W, N<->S, E<->W, E<->S, W<->S
    vector<int> ret = {shortest_d[1],
                        shortest_d[2],
                        shortest_d[3],
                        shortest_d[6],
                        shortest_d[7],
                        shortest_d[11],
    };
    return ret;
}

/*
void recursion_loop(map<char, Room> room_data, int n_recursion){
    // NOTE: Recursively 

    for (size_t ii = 0; ii < n_recursion; ii++) {

        // TODO: These dynamically, do they even increase if 
        int rows = lines.size();
        int cols = lines[0].size();
        int V = rows * cols;
        
        vector<vector<vector<int>>> adj(V);
        
        for (int ii = 0; ii < rows; ii++) {
            for (int jj = 0; jj < cols; jj++) {
                if (lines[ii][jj] == '#') continue;
                int idx = ii * cols + jj;
                if (ii > 0 && lines[ii-1][jj] != '#')
                    adj[idx].push_back({idx - cols, 1});
                if (ii < rows-1 && lines[ii+1][jj] != '#')
                    adj[idx].push_back({idx + cols, 1});
                if (jj > 0 && lines[ii][jj-1] != '#')
                    adj[idx].push_back({idx - 1, 1});
                if (jj < cols-1 && lines[ii][jj+1] != '#')
                    adj[idx].push_back({idx + 1, 1});
            }
        }

    
    }

}
*/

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
    long long int silver_count = 0;
    // GOld
    long long int gold_count = 0;

    // read data
    vector<string> lines = {};
    
    // PERF: Create a tuple that contains the recursive and 
    // mundane maps, and compute the distance from all sides to
    // other sides in mundane map -> this is weights for
    // the graph

    using Room = tuple<vector<string>, vector<string>, vector<int>>;
    map<char, Room> room_data;
    int cols;
    char room;
    vector<string> recursive_mode, mundane_mode;
    int tracking = 0;
    while (std::getline(f, line)) {
        if (tracking == 0){room = line[6];}
        if (line.empty() && tracking != 3) {
            tracking += 1;
        }
        else if (tracking == 1) {
            recursive_mode.push_back(line);
            cols = line.size();
        }
        else if (tracking == 2) {
            mundane_mode.push_back(line);
        }
        else if (tracking==3) {
            vector<int> d = grid_loop(mundane_mode);
            room_data[room] = {recursive_mode, mundane_mode, d};
            recursive_mode = {};
            mundane_mode = {};
            tracking = 0;
            continue;
        }
    }
    vector<int> d = grid_loop(mundane_mode);
    room_data[room] = {recursive_mode, mundane_mode, d};

    // NOTE:  N<->E, N<->W, N<->S, E<->W, E<->S, W<->S
    cout << "\nDirection of distances:\n" << "N<->E, N<->W, N<->S, E<->W, E<->S, W<->S \n"<< endl;
    for (const auto& [key, value] : room_data) {
        cout << "Room: " << key << endl;
        for (size_t ii = 0; ii < get<2>(value).size(); ii++) {
            cout << get<2>(value)[ii] << " ";
        }
        cout << endl;
    }
    cout << endl;
    // WARNING: Watch out for one-off errors (moving from room to another)

    // TODO: Use recursive map to perform the recursion
    //
    int n_recursion = 8;
    //recursion_loop(room_data, n_recursion);
    // TODO: Create weighted graph using the min distances to each side
    //    and the populated recursion map

    // TODO: Dijkstra or A* to find the smallest path.
    
    //cout << "Correct: " << min << '\n';
    std::cout << "Silver: " << silver_count << '\n';
    std::cout << "Gold: " << gold_count << '\n';
    f.close();

    return 0;
}
