/*

    Was a bit of a stuggle but really nice puzzle.
    Quite quickly with pen and paper I noticed that the puzzle is constructed so
   that only the middle of each side can have IO. I had the idea of computing
   the distances of each room and then using those to reduce the map, but it
   took a couple of days to figure out how the recursion loop should be
   constructed.

    5/5 one of the top AoC puzzles.

 */

#include <algorithm> // for std::copy
#include <cassert>
#include <climits>
#include <cmath>
#include <complex>
#include <fstream>
#include <iostream>
#include <list>
#include <map>
#include <numeric>
#include <queue>
#include <regex>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

using Dir = pair<int, int>;
vector<Dir> dirs = {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}, {2, 3}};

using Room = tuple<vector<string>, vector<string>, map<Dir, long long int>>;

void dijkstra(vector<long long int> &dist,
              vector<vector<vector<long long int>>> &adj, int src) {
    using P = pair<long long int, int>;
    priority_queue<P, vector<P>, greater<P>> pq;

    // Distance from source to itself is 0
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        // Skip outdated entries
        if (d > dist[u]) {
            continue;
        }
        // Traverse adjacent vertices
        for (const auto &x : adj[u]) {
            int v = x[0];
            long long int weight = x[1];

            // Update distance if a shorter path is found
            if (dist[v] > d + weight) {
                dist[v] = d + weight;
                pq.push({dist[v], v});
            }
        }
    }
}

map<Dir, long long int> grid_loop(vector<string> lines) {
    // NOTE:  construct adjacency list
    int rows = lines.size();
    int cols = lines[0].size();
    int V = rows * cols;
    vector<vector<vector<long long int>>> adj(V);

    for (int ii = 0; ii < rows; ii++) {
        for (int jj = 0; jj < cols; jj++) {
            if (lines[ii][jj] == '#')
                continue;
            int idx = ii * cols + jj;
            if (ii > 0 && lines[ii - 1][jj] != '#')
                adj[idx].push_back({idx - cols, 1});
            if (ii < rows - 1 && lines[ii + 1][jj] != '#')
                adj[idx].push_back({idx + cols, 1});
            if (jj > 0 && lines[ii][jj - 1] != '#')
                adj[idx].push_back({idx - 1, 1});
            if (jj < cols - 1 && lines[ii][jj + 1] != '#')
                adj[idx].push_back({idx + 1, 1});
        }
    }

    // NOTE: Run dijkstra
    vector<long long int> dist(V, LLONG_MAX);
    vector<long long int> shortest_d = {};

    // int division is floor so 5/2 gives us 2 -> correct index when starting
    // from 0 NOTE: we assume, that every map has uneven num of rows and cols
    vector<int> corners = {cols / 2, (rows / 2) * cols,
                           (rows / 2) * cols + cols - 1,
                           (rows - 1) * cols + cols / 2};
    for (auto start : corners) {
        vector<long long int> dist(V, LLONG_MAX);
        dijkstra(dist, adj, start);
        // cout << "Dist from " << start << " to "<<endl;
        for (auto corner : corners) {
            // cout << corner << " " <<dist[corner] << endl;
            shortest_d.push_back(dist[corner]);
        }
    }
    // NOTE:  N<->E, N<->W, N<->S, E<->W, E<->S, W<->S
    vector<long long int> ret = {
        shortest_d[1], shortest_d[2], shortest_d[3],
        shortest_d[6], shortest_d[7], shortest_d[11],
    };
    map<Dir, long long int> return_map;
    int ii = 0;
    for (auto dir : dirs) {
        return_map[dir] = ret[ii];
        ii++;
    }
    return return_map;
}

using RoomEntry = std::pair<std::pair<int, int>, long long int>;

void recursion_loop(map<char, Room> &room_data, int n_recursion) {
    // NOTE: The idea is that instead of creating the grid, we just compute
    // the shortest distance from each side to other sides (dirs), and then use
    // these in the next recursion loop.
    // We don't have to construct the full grid, when we know that for example
    // room t will always have x distances. -> with recursion we just replace
    // the distances with the previous layer.

    // rows and cols
    const auto &grid = get<0>(room_data.at('T'));
    int rows = grid.size();
    int cols = grid.at(0).size();

    // 4 times the indices so that each incoming direction is own idx
    int V = rows * cols * 4;
    // Define lambda function for computing new index based on which side
    const auto vertex = [](int cell, int side) { return 4 * cell + side; };

    // recursion loop
    for (int kk = 0; kk < n_recursion; kk++) {
        cout << kk << endl;

        // store the previous weights, otherwise loop updates them
        map<char, map<Dir, long long int>> previous_weights;
        for (const auto &[name, room] : room_data) {
            previous_weights.emplace(name, get<2>(room));
        }

        // Loop rooms, construct adjacency list and use dijkstra to find the
        // shortest distances to all sides.
        for (auto [room_name, room] : room_data) {
            vector<vector<vector<long long int>>> adj(V);
            vector<long long int> dist(V, LLONG_MAX);

            for (int ii = 0; ii < rows; ii++) {
                for (int jj = 0; jj < cols; jj++) {
                    int idx = ii * cols + jj;

                    // Access the tuple of the current room in the recusive map
                    char subroom = get<0>(room)[ii][jj];
                    auto subroom_weights = previous_weights.at(subroom);

                    // Nodes from rooms sides to other sides, for example from
                    // top to east
                    for (const auto &[key, weight] : subroom_weights) {
                        if (weight == LLONG_MAX)
                            continue;
                        int from = vertex(idx, key.first);
                        int to = vertex(idx, key.second);
                        adj[from].push_back({to, weight});
                        adj[to].push_back({from, weight});
                    }
                    // Add changing rooms costs 1.
                    if (ii + 1 < rows) {
                        int from = vertex(idx, 3);
                        int to = vertex(idx + cols, 0);
                        adj[from].push_back({to, 1});
                        adj[to].push_back({from, 1});
                    }
                    if (jj + 1 < cols) {
                        int from = vertex(idx, 2);
                        int to = vertex(idx + 1, 1);
                        adj[from].push_back({to, 1});
                        adj[to].push_back({from, 1});
                    }
                }
            }

            // NOTE: Compute the path to all corners and update the distances
            // for this room
            vector<long long int> shortest_d;
            const vector<int> wall_midpoints = {
                vertex(cols / 2, 0),
                vertex((rows / 2) * cols, 1),
                vertex((rows / 2) * cols + cols - 1, 2),
                vertex((rows - 1) * cols + cols / 2, 3),
            };

            for (auto start : wall_midpoints) {
                vector<long long int> dist(V, LLONG_MAX);
                dijkstra(dist, adj, start);
                for (auto corner : wall_midpoints) {
                    shortest_d.push_back(dist[corner]);
                }
            }

            // Update the distances of the room.
            // N<->E, N<->W, N<->S, E<->W, E<->S, W<->S
            vector<long long int> new_distances = {
                shortest_d[1], shortest_d[2], shortest_d[3],
                shortest_d[6], shortest_d[7], shortest_d[11],
            };
            int ii = 0;
            cout << "New distances: " << endl;
            for (auto dir : dirs) {
                get<2>(room_data.at(room_name))[dir] = new_distances[ii];
                cout << new_distances[ii] << " ";
                ii++;
            }
            cout << endl;
        }
    }
}

int main(int argc, char *argv[]) {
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

    // read data
    vector<string> lines = {};

    // PERF: Create a tuple that contains the recursive and
    // mundane maps, and compute the distance from all sides to
    // other sides in mundane map -> this is weights for
    // the graph
    map<char, Room> room_data;
    char room;
    vector<string> recursive_mode, mundane_mode;
    int tracking = 0;
    while (std::getline(f, line)) {
        if (tracking == 0) {
            room = line[6];
        }
        if (line.empty() && tracking != 3) {
            tracking += 1;
        } else if (tracking == 1) {
            recursive_mode.push_back(line);
        } else if (tracking == 2) {
            mundane_mode.push_back(line);
        } else if (tracking == 3) {
            map<Dir, long long int> d = grid_loop(mundane_mode);
            room_data[room] = {recursive_mode, mundane_mode, d};
            recursive_mode = {};
            mundane_mode = {};
            tracking = 0;
            continue;
        }
    }
    map<Dir, long long int> d = grid_loop(mundane_mode);
    room_data[room] = {recursive_mode, mundane_mode, d};

    // NOTE:  N<->E, N<->W, N<->S, E<->W, E<->S, W<->S

    // TODO: Recursion
    int n_recursion = 9;
    recursion_loop(room_data, n_recursion);

    silver_count = get<2>(room_data.at('T'))[{1, 2}];
    std::cout << "Silver: " << silver_count << '\n';
    f.close();

    return 0;
}
