#include "../common/input.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <sstream>
#include <unordered_map>
#include <queue>

// Idea:
// 1) Reconstruct a local coordinate system (u, v) for the entire grid graph using Manhattan distances from three corners.
// (pick corner A as origin (0, 0), identify its opposite corner D (maximum distance), and use the two adjacent corners B and C as orthogonal axes)
// 2) Compute each node's local coordinates:
//  u = (dist(A, x) - dist(B, x) + dist(A, B)) / 2
//  v = (dist(A, x) - dist(C, x) + dist(A, C)) / 2
// 3) Test all 8 symmetries of the square (4 rotations x 2 reflections), anchoring light 1 at (47, 30) to fix the translation offset, until lights 2 and 3 simultaneously match (29, 59) and (56, 35), then project target light 2026 into world coordinates
// Complexity: O(V + E) time and O(V + E) space, dominated by 4 BFS from the corners plus a linear scan over all nodes

// Represents a 2D integer grid coordinate
struct Point {
    int x;
    int y;
};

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
std::unordered_map<int,int> bfs_distances(int start_node, const std::unordered_map<int, std::vector<int>>& nodes_map){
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

// Returns the corner index (0..3) diagonally opposite to corner ID_A by maximizing distance from A
int calculate_opposite_corner_ID(const std::vector<int>& corners, const std::vector<std::unordered_map<int, int>>& dists_from_corners, int ID_A){
    int idx_D = 0;
    int max_dist_from_A = -1;

    for (int i = 0; i < 4; ++i) {
        int dist = dists_from_corners[ID_A].at(corners[i]);

        if (dist > max_dist_from_A){
            max_dist_from_A = dist;
            idx_D = i;
        }

    }
    return idx_D;
}

// Returns the two corner indices adjacent to idx_A
std::vector<int> return_adj_corners(int idx_A, int idx_D){
    std::vector<int> adj_indices;
    for (int i = 0; i < 4; ++i) {
        if (i != idx_A && i != idx_D){
            adj_indices.push_back(i);
        }
    }
    return adj_indices;
}

// Assigns local 2D coordinates (u, v) to every node with corner A anchored at (0, 0)
std::unordered_map<int, Point> build_local_grid(const std::vector<int>& corners, const std::vector<std::unordered_map<int, int>>& dists_from_corners){
    //origin point is A -> corners[0] and D is the opposite corner point
    int idx_A = 0;
    int idx_D = calculate_opposite_corner_ID(corners, dists_from_corners, idx_A);

    //Adjecent corners points
    std::vector<int> adj_corners_to_A = return_adj_corners(idx_A, idx_D);
    int idx_B = adj_corners_to_A[0];
    int idx_C = adj_corners_to_A[1];

    int Wm1 = dists_from_corners[idx_A].at(corners[idx_B]); // dist(A, B)
    int Hm1 = dists_from_corners[idx_A].at(corners[idx_C]); // dist(A, C)

    // Create new LOCAL grid with origina A = (0,0)
    std::unordered_map<int, Point> local_coords;
    for (const auto& [node_id, dA] : dists_from_corners[idx_A]) {
        int dB = dists_from_corners[idx_B].at(node_id);
        int dC = dists_from_corners[idx_C].at(node_id);

        int u = (dA - dB + Wm1) / 2;
        int v = (dA - dC + Hm1) / 2;
        local_coords[node_id] = {u, v};
    }
    return local_coords;
}

// Applies one of the 8 square symmetries (orientation 0..3: rotations; 4..7: reflected rotations)
Point apply_orientation(Point p, int orientation){
    int x = p.x;
    int y = p.y;

    if (orientation >= 4) {
        std::swap(x, y); 
    }

    switch (orientation % 4) {
        case 0: return {x, y}; // 0°
        case 1: return {-y, x}; // 90°
        case 2: return {-x, -y}; // 180°
        case 3: return {y, -x}; // 270°
    }
    return {x, y};
}

// Finds the orientation and translation aligning anchors 1, 2, 3 and returns target_node world coordinates
Point find_target_coordinates(const std::unordered_map<int, Point>& local_coords, int target_node) {
    const Point anchor_1{47, 30};
    const Point anchor_2{29, 59};
    const Point anchor_3{56, 35};

    for (int orientation = 0; orientation < 8; ++orientation) {
        Point p1 = apply_orientation(local_coords.at(1), orientation);
        Point p2 = apply_orientation(local_coords.at(2), orientation);
        Point p3 = apply_orientation(local_coords.at(3), orientation);

        int offset_x = anchor_1.x - p1.x;
        int offset_y = anchor_1.y - p1.y;

        if (p2.x + offset_x == anchor_2.x && 
            p2.y + offset_y == anchor_2.y &&
            p3.x + offset_x == anchor_3.x && 
            p3.y + offset_y == anchor_3.y) 
            {
            Point target = apply_orientation(local_coords.at(target_node), orientation);
            return {target.x + offset_x, target.y + offset_y};
            }
    }
    return {0, 0};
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

        // Calculate distance d(A, x), d(B, x), d(C, x) (from all 4 corners)
        std::vector<std::unordered_map<int,int>> dists_from_corners;
        for (int c : corners)
            dists_from_corners.push_back(bfs_distances(c, nodes_map));

        // Build local (u, v) coordinates and find real coordinates of 2026
        std::unordered_map<int, Point> local_coords = build_local_grid(corners, dists_from_corners);

        Point target_coords = find_target_coordinates(local_coords, 2026);

        std::cout << target_coords.x << "," << target_coords.y << '\n';
        


    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}