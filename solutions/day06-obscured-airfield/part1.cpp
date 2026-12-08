#include "../common/input.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>
#include <unordered_map>
#include <queue>

// Idea:
// 1) Model the tangled lighting system as an undirected grid graph where lights are nodes and wires are edges
// 2) Identify the 4 grid corners as the unique nodes with degree 2
// 3) Run a Breadth-First Search from each of the 4 corners to compute shortest-path Manhattan distances to every node
// 4) Find the center light as the graph center (the node minimizing its maximum distance / eccentricity to all 4 corners)
// Complexity: O(V + E) time and O(V + E) space, since we run exactly 4 BFS over the grid graph

// Parses an adjacency line (e.g., "5-7,6,2") and inserts undirected edges into nodes_map
void parse_line_to_node(const std::string& line, std::unordered_map<int, std::vector<int>>& nodes_map){
    int dash_pos = line.find('-');
    int first_light_id = stoi(line.substr(0, dash_pos));
    std::string lights_id_remaining = line.substr(dash_pos + 1);

    std::stringstream ss(lights_id_remaining);
    std::string light;

    while (getline(ss, light, ',')){
        if (light.empty()) continue; 
        int light_id = stoi(light);
        nodes_map[first_light_id].push_back(light_id);
        nodes_map[light_id].push_back(first_light_id);
    }
}

// Returns all node IDs with degree 2, corresponding to the 4 corners of the square grid
std::vector<int> find_nodes_with_2_neighbors(std::unordered_map<int, std::vector<int>>& nodes_map){
    std::vector<int> nodes_with_2_neighbors;
    for (auto &pair: nodes_map){
        if(pair.second.size() == 2){
            nodes_with_2_neighbors.push_back(pair.first);
        }
    }
    return nodes_with_2_neighbors;
}

//BFS to calculate distances
std::unordered_map<int,int> bfs_distances(int start_node, const std::unordered_map<int, std::vector<int>>& nodes_map) {
    std::unordered_map<int, int> dist;
    std::queue<int> q;

    dist[start_node] = 0;
    q.push(start_node);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v: nodes_map.at(u)){
            if (!dist.count(v)){
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

// Returns the node ID that minimizes maximum distance (eccentricity) across the 4 corners
int find_center_by_minimal_excentrecity(const std::unordered_map<int, std::vector<int>>& nodes_map, const std::vector<std::unordered_map<int,int>>& dists_from_corners){
    int center_node = -1;
    int minimal_max_ecc = INT_MAX;

    for (const auto& [v, _]: nodes_map){
        int max_ecc_for_current_node = 0;

        for (const auto& d : dists_from_corners){
            max_ecc_for_current_node = std::max(max_ecc_for_current_node, d.at(v));
        }

        if (minimal_max_ecc > max_ecc_for_current_node){
            minimal_max_ecc = max_ecc_for_current_node;
            center_node = v;
        }
    }
    return center_node;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    try {
        std::vector<std::string> lines = read_lines(argv[1]); 
        std::unordered_map<int, std::vector<int>> nodes_map;

        for(const auto& line: lines){
            parse_line_to_node(line, nodes_map);
        }

        std::vector<int> corners = find_nodes_with_2_neighbors(nodes_map);

        std::vector<std::unordered_map<int,int>> dists_from_corners;
        for (int c : corners)
            dists_from_corners.push_back(bfs_distances(c, nodes_map));

        int center = find_center_by_minimal_excentrecity(nodes_map, dists_from_corners);

        std::cout << "Center Node: " << center << '\n';


    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}