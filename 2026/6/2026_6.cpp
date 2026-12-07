/*

Really hard until realized the idea.
Really hard after that until realized to utilize corner points.

:DD


Silver: 
    - Middle one has the minimum sum of shortest paths to all the nodes (eccentricity)
    - Using Floyd-Warshall Algorithm (this is O(n^3))
    -> Slow AF :D

Gold:
    - We have distances to every point -> we know the distances to target
    from out known points. 
    - You could solve where the three diamond shaped boundaries cross
    -> with just the known 3 points you get multiple results, since they 
    align so that the boundaries are partly on top of each other (plot in Desmos proves)

    -> needed to first find coordinates for one corner point and then add that
    to the known points and solve for target.

    - All of the points give > 1 solutions, one of them gave only three points, so
    I just tried them all. If you would want the exact solution, you would need to solve
    multiple corner points before solving target. 

    I didn't have time for that :DD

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
#include <limits>

#define INF INT_MAX

using namespace std;

// From GeeksForGeeks
void floydWarshall(vector<vector<int>> &dist) {
    int V = dist.size();

    // for each intermediate vertex
    for (int k = 0; k < V; k++) {

        // Pick all vertices as source one by one
        for (int i = 0; i < V; i++) {

            // Pick all vertices as destination
            // for the above picked source
            for (int j = 0; j < V; j++) {

                // shortest path from i to j 
                if(dist[i][k] != INF && dist[k][j]!= INF )
                    dist[i][j] = min(dist[i][j],
                                     dist[i][k] + dist[k][j]);
            }
        }
    }
}

struct Coords {
    int x, y, manhattan_to_target;
    
    bool operator<(const Coords& other) const {
        if (x != other.x) {
            return x < other.x;
        }
        return y < other.y;
    }
};


set<Coords> find_point(vector<Coords> points){
    int max_manhattan = 0;
    for (auto point: points){
        if (point.manhattan_to_target > max_manhattan){max_manhattan=point.manhattan_to_target;}
    }

    std::vector<int> uLines, vLines;
    for (int i = 0; i < 3; ++i) {
        int a = points[i].x + points[i].y;
        int b = points[i].x - points[i].y;
        uLines.push_back(a + points[i].manhattan_to_target);
        uLines.push_back(a - points[i].manhattan_to_target);
        vLines.push_back(b + points[i].manhattan_to_target);
        vLines.push_back(b - points[i].manhattan_to_target);
        cout << "Dist: " << points[i].manhattan_to_target << '\n'; 
    }

    std::set<Coords> result;

    for (int u : uLines){
        for (int v : vLines){
            if ((u + v) % 2 != 0 || (u - v) % 2 != 0)
                continue;

            int x = (u + v) / 2;
            int y = (u - v) / 2;
            bool valid = true;
            for (int i = 0; i < 3; ++i) {
                int distance =
                    abs(x - points[i].x) + abs(y - points[i].y);

                if (distance != points[i].manhattan_to_target) {
                    valid = false;
                    break;
                }
            }
            if (valid)
                result.insert({x, y, 0});
        }
    }
    
    // Now we have the line end points -> need to fill those points
    const Coords& center = points.front();
    const int radius = center.manhattan_to_target;
    
    for (int dx = -radius; dx <= radius; ++dx) {
        const int x = center.x + dx;
        const int dy = radius - std::abs(dx);
    
        for (int y : {center.y - dy, center.y + dy}) {
            const bool valid = std::all_of(
                points.begin(), points.end(),
                [x, y](const Coords& point) {
                    return abs(x - point.x) + std::abs(y - point.y)
                        == point.manhattan_to_target;
                });
    
            if (valid) {
                result.insert({x, y, 0});
            }
        }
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
    map<int, vector<int>> row_map = {};
    int a;
    regex del(",");

    int n_vertices = 0;
    while (f >> line) {
        int pos = line.find("-");
        a = stoi(line.substr(0, pos))-1;
        string connections = line.substr(pos+1, line.size()-1);

        if (a-1 > n_vertices){n_vertices = a-1;}
        
        sregex_token_iterator it(connections.begin(), connections.end(), del, -1);
        sregex_token_iterator end;
        while (it != end) {
            if (stoi(*it)-1 > n_vertices){n_vertices = stoi(*it)-1;}
            row_map[a].push_back(stoi(*it)-1);
            ++it;
        }
    }
    
    n_vertices = n_vertices+1;

    vector<vector<int>> dist(n_vertices, vector<int>(n_vertices, INF));
    
    for (size_t ii = 0; ii < n_vertices; ++ii){
        dist[ii][ii] = 0;
    }

    for (const auto& [key, connection_vector] : row_map) {
        for(auto v : connection_vector) {
            // add conenction to both directions
            dist[key][v] = 1;
            dist[v][key] = 1;
        }
    }
    
    // Get the corners:
    vector<int> corners;
    for (size_t ii=0; ii<dist.size(); ++ii){
        int n_connections = 0;
        for (size_t jj=0; jj<dist.size(); ++jj){
            if (dist[ii][jj] == 1) {n_connections++;}
        }
        if (n_connections == 2) {
            corners.push_back(ii);
            cout << "Corner idx: " << ii << endl;
        }
    }

    // Run Floyd-Warshall, it modifies dist to be the shortest dist
    floydWarshall(dist);

    int min_sum = INF;
    for(size_t i = 0; i < dist.size(); i++) {
        int row_sum = 0;
        for(size_t j = 0; j < dist[i].size(); j++) {
            row_sum += dist[i][j];
        }
        if (row_sum < min_sum){
            min_sum = row_sum;
            silver_count = i;
        }
    }
    silver_count = silver_count+1;  // Correction, since nodes are transformerd to start from 0
    
    /*
    GOLD
    
    With Floyd-Warshall we get the manhattan distance to all points

    First find coordinates of one corner using
    the diamond shape around known points and distance
    
    then add that point to the known points and find target. 
    */
    int target;
    vector<Coords> points = {};
    if (std::string(argv[1]) == "example"){
        target = corners[3];
        points = {{11, 20, dist[0][target]},
                        {10, 22, dist[1][target]},
                        {12, 20, dist[2][target]}};
    }
    else {
        target = corners[0];
        points = {{47, 30, dist[0][target]},
                        {29, 59, dist[1][target]},
                        {56, 35, dist[2][target]}};
    }

    set<Coords> result = find_point(points);
    string gold_count;
    auto first = *result.begin();
    auto second = *result.end();
    
    Coords po;
    int po_target = target;
    for (const Coords& point : result) {
        std::cout << "Corner point coordinates: " << point.x << ',' << point.y << '\n';
        po = point;
    }

    points = {};
    if (std::string(argv[1]) == "example"){
        int target = 7-1;
        points = {{11, 20, dist[0][target]},
                        {10, 22, dist[1][target]},
                        {12, 20, dist[2][target]},
                        {po.x, po.y, dist[po_target][target]}};
    }
    else {
        int target = 2026-1;        // -1 so that point -> index
        points = {{47, 30, dist[0][target]},
                        {29, 59, dist[1][target]},
                        {56, 35, dist[2][target]},
                        {po.x, po.y, dist[po_target][target]}};
    }
    
    result = find_point(points);
    gold_count;
    first = *result.begin();
    second = *result.end();
    for (const Coords& point : result) {
        std::cout << "Gold: " << point.x << ',' << point.y << '\n';
    }

    /*
    This outputs three possible points, you can try them and see what works.

    To get only one point, one would need to utilize more corner points in the optimization
    and try what gives only one solution then. 
    */

    
    //cout << "Correct: " << min << '\n';
    std::cout << "Silver: " << silver_count << '\n';
    std::cout << "Gold: " << gold_count << '\n';
    f.close();

    return 0;
}
