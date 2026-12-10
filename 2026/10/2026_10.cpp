/*

   The silver was easy and the gold took time. I quite quickly realized what algorithm should be used, but
   coming up with the heuristic function and how to fill the queue took some time.

    Silver: Dijkstra with adjacency list. flattened indices so it is easier to manipulate them.

    Gold: A* search. Basically the idea is that I my heuristic is the max of manhattan distances from the
            robots to the targets and then min-heap queue ensures that we always check the closest one first.
            
            The A* examples online are quite confusing so it took a while to figure out how it should be made.

            This is fairly slow. I think if the heuristic were something like BFS from the robot to target shortest
            distance, it could be faster.
            This is left for the reader as an exercise.

    Some assumptions here are that the paths are so that robots are restricted to one area only.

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

using namespace std;




void dijkstra(vector<int>& dist, vector<vector<int>> &adj, int src){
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
            int v = x;
            int weight = 1;
    
            // Update distance if a shorter path is found
            if (dist[v] > d + weight)
            {
                dist[v] = d + weight;
                pq.push({dist[v], v});
            }
        }
    }
}


int manhattan(int a, int b, int cols) {
    return abs(a / cols - b / cols) + abs(a % cols - b % cols);
}


int get_max_rob_distance(vector<int> robots, vector<int> targets, int cols){
    
    int max_dist = 0;
    int d;
    for (size_t ii = 0; ii < robots.size(); ii++) {
        d = manhattan(robots[ii], targets[ii], cols);
        if ( d > max_dist) {max_dist = d;}
    }
    return max_dist;
}


int A_star(vector<vector<int>> &adj, vector<int> robots, vector<int> targets, int cols){
    
    // These are the right left down up moves for flattened idx
    vector<int> moves = {1, -1, cols, -cols};

    int V = adj.size();
    
    using P = tuple<int, int, vector<int>>;
    // priority queue -> greater makes min-heap
    priority_queue<P, vector<P>, greater<P>> pq;
    
    set<vector<int>> robot_positions = {};
    
    pq.push({get_max_rob_distance(robots, targets, cols), 0, robots});
    
    while (!pq.empty())
    {
        auto [d, n_moves, robs] = pq.top();
        pq.pop();
        if (robs == targets){
            return n_moves;
        }
        
        if (robot_positions.contains(robs)) {
            continue;
        }
        
        robot_positions.insert(robs);
        // for the new position try all the moves
        for (auto move : moves)
        {
            vector<int> next_robs = robs;
            // Move each robot if they can move to the direction
            for (size_t ii = 0; ii < next_robs.size(); ii++) {
                int u = robs[ii];
                int v = u + move;
                
                if (find(adj[u].begin(), adj[u].end(), v) != adj[u].end()) {
                    next_robs[ii] = v;
                }
            }

            if (next_robs == robs) {continue;}
    
            // If new robot configuration isn't in queue -> add it 
            if (!robot_positions.contains(next_robs))
            {
                // need to add n_moves +1 to the distance to correctly get the d sorted
                pq.push({get_max_rob_distance(next_robs, targets, cols) + n_moves +1, n_moves+1, next_robs});
            }
        }
    }
}


tuple<int, int> grid_loop(vector<string> lines){
    int silver_count = 0;
    int gold_count = 0;
    // construct adjacency list
    int rows = lines.size();
    int cols = lines[0].size();
    int V = rows * cols;
    
    vector<vector<int>> adj(V);
    
    vector<int> robot_idxs = {};
    vector<int> shelter_idxs = {};
    
    for (int ii = 0; ii < rows; ii++) {
        for (int jj = 0; jj < cols; jj++) {
            if (lines[ii][jj] == '#') continue;
    
            int idx = ii * cols + jj;
    
            if (lines[ii][jj] == '@') robot_idxs.push_back(idx);
            if (lines[ii][jj] == 'S') shelter_idxs.push_back(idx);
            
            if (ii > 0 && lines[ii-1][jj] != '#')
                adj[idx].push_back(idx - cols);
            if (ii < rows-1 && lines[ii+1][jj] != '#')
                adj[idx].push_back(idx + cols);
            if (jj > 0 && lines[ii][jj-1] != '#')
                adj[idx].push_back(idx - 1);
            if (jj < cols-1 && lines[ii][jj+1] != '#')
                adj[idx].push_back(idx + 1);
        }
    }

    // For all robots run djikstra and then find the shortest
    // path to shelter distance
    vector<int> dist(V, INT_MAX);
    
    for(auto robot : robot_idxs) {
        int shortest = INT_MAX;
        vector<int> dist(V, INT_MAX);
        dijkstra(dist, adj, robot);
        for(auto shelter : shelter_idxs) {
            if (dist[shelter] < shortest) {
                shortest = dist[shelter];
            }
        }
        cout << "ROBOT: " << robot << " SHORTEST: " << shortest << endl;
        silver_count += shortest;
    }
    
    // Get the shortest path with A*
    gold_count = A_star(adj, robot_idxs, shelter_idxs, cols);
    return {silver_count, gold_count};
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
    long long int silver_count = 1;
    // GOld
    long long int gold_count = 1;

    // read data
    vector<string> lines = {};
    while (std::getline(f, line)) {
        if (line.empty()) {
            auto [s, g] = grid_loop(lines);
            silver_count *= s;
            gold_count *= g;
            cout << "Gold: " << g << endl;
            lines = {};
        }
        else{lines.push_back(line);}
    }
    
    //cout << "Correct: " << min << '\n';
    std::cout << "Silver: " << silver_count << '\n';
    std::cout << "Gold: " << gold_count << '\n';
    f.close();

    return 0;
}
