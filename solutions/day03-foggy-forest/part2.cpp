#include "../common/input.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <utility>

// Idea:
// 1) Any square (aligned or rotated) is uniquely determined by one directed edge between two distinct '#' A = (row_1, col_1) and B = (row_2, col_2)
// 2) Let v = (dr, dc) = (row_2 - row_1, col_2 - col_1). Rotating v by 90 degrees gives the perpendicular vector v_perp = (-dc, dr), which determines the other two corners: C = B + v_perp and D = A + v_perp
// Since each square has 4 directed edges in counter-clockwise order (A->B, B->C, C->D, D->A), checking every ordered pair (A, B) counts each valid square exactly 4 times, so we divide by 4
// Complexity: O(T^2) time and O(T) space, where T is the number of '#' in the grid ( O((R * C)^2) time and O(R * C) space in the worst case when the grid is full of '#')

using Point = std::pair<int,int>;

// Splits input lines into separate grids delimited by empty lines
std::vector<std::vector<std::string>> split_by_empty_lines(const std::vector<std::string>& lines){
    std::vector<std::vector<std::string>> blocks;
    std::vector<std::string> current;

    for (const auto& line : lines) {
        if (line.empty()){
            if (!current.empty()) {
                blocks.push_back(std::move(current));
                current.clear();
            }
        } else {
            current.push_back(line);
        }
    }
    if (!current.empty()) {
    blocks.push_back(std::move(current));
    }

    return blocks;
}

// Collects all '#' coordinates as candidate square vertices
std::set<std::pair<int,int>> create_candidates(const std::vector<std::string>& grid, int total_rows, int total_columns){
    std::set<std::pair<int,int>> candidates;
    for (int row = 0; row < total_rows; ++row){
        for (int col = 0; col < total_columns; ++col){
            if (grid[row][col] == '#'){
                candidates.insert({row, col});
            }
        }
    }
    return candidates;
}

// Checks whether a coordinate lies within the grid boundaries
bool verify_point_inside_grid(Point point, int total_rows, int total_columns){
    return 0 <= point.first && point.first < total_rows &&
        0 <= point.second && point.second < total_columns;
}

// Projects a 90-degree perpendicular edge from A->B and verifies if both remaining corners exist and are '#'
bool verify_square(const std::vector<std::string>& grid, int row_1, int row_2, int col_1, int col_2, int total_rows, int total_columns) {
    int row_distance = row_2 - row_1;
    int col_distance = col_2 - col_1;

    Point perpendicular{-col_distance, row_distance};

    Point c_candidate{row_2 + perpendicular.first, col_2 + perpendicular.second};
    Point d_candidate{row_1 + perpendicular.first, col_1 + perpendicular.second};

    if (verify_point_inside_grid(c_candidate, total_rows, total_columns) && verify_point_inside_grid(d_candidate, total_rows, total_columns) && 
        grid[c_candidate.first][c_candidate.second] == '#' && grid[d_candidate.first][d_candidate.second] == '#'){
            return true;
        }
    return false;
}

// Counts all squares by testing every ordered pair of distinct '#' and dividing by 4
int calculate_possible_squares_in_grid(const std::vector<std::string>& grid, std::set<std::pair<int,int>>& corners_candidates, int total_rows, int total_columns){
    int total_squares = 0;
    for (auto [row_1, col_1] : corners_candidates) {
        for (auto [row_2, col_2] : corners_candidates) {
            // Verify if is the same point
            if (row_1 == row_2 && col_1 == col_2){
                continue;
            }
            if (verify_square(grid, row_1, row_2, col_1, col_2, total_rows, total_columns)){
                total_squares++;
            }
        }
    }
    return total_squares / 4;
}

// Returns the total number of aligned and rotated squares in a single grid
int count_squares_in_grid(const std::vector<std::string>& grid){
    if (grid.empty()){
        return 0;
    }

    int rows = grid.size();
    int columns = grid[0].size();
    int total_squares;
    
    auto corners_candidates = create_candidates(grid, rows, columns);
    total_squares = calculate_possible_squares_in_grid(grid, corners_candidates, rows, columns);

    return total_squares;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    try {
        std::vector<std::string> lines = read_lines(argv[1]);
        std::vector<std::vector<std::string>> blocks = split_by_empty_lines(lines);
        for (const auto& grid : blocks) {
            int total_square_in_grid;
            total_square_in_grid = count_squares_in_grid(grid);
            std::cout << "Total Squares: " << total_square_in_grid << '\n';
        }
        
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}