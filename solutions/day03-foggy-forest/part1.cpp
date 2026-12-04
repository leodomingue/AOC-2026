#include "../common/input.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <set>

// Idea:
// 1) Any grid-aligned square is uniquely defined by its top edge: two '#' on the same row at columns (first_corner, second_corner) with first_corner < second_corner
// 2) That top edge fixes the side length d = second_corner - first_corner, which determines the exact coordinates of the two bottom corners: (row + d, first_corner) and (row + d, second_corner)
// 3) For every '#' acting as a top-left candidate, we scan rightwards on the same row for top-right '#' and check if the two projected bottom corners also contain '#'
// Complexity: O(R * C * min(R, C)) time in the worst case (a grid full of '#'), and O(R * C) space to store candidate coordinates (R = rows, C = columns)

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

// Collects all '#' positions that can act as the top-left corner of a square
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

// Projects the top edge downward by its width and checks if both bottom corners are '#'
bool verify_square(const std::vector<std::string>& grid, int actual_row, int first_corner, int second_corner, int total_rows) {
    int distance_between_up_corners = second_corner - first_corner;
    int row_bottom = actual_row + distance_between_up_corners;
    if (row_bottom >= total_rows){
        return false;
    }
    return grid[row_bottom][first_corner] == '#' && grid[row_bottom][second_corner] == '#';
}

// Counts all valid squares by pairing each top-left candidate with every '#' to its right
int calculate_possible_squares_in_grid(const std::vector<std::string>& grid, std::set<std::pair<int,int>> left_up_corners_candidates, int total_rows, int total_columns){
    int total_squares = 0;
    for (auto [row, first_corner] : left_up_corners_candidates) {
        // Scan only to the right (second_corner > first_corner)
        for (int second_corner = first_corner + 1; second_corner < total_columns; ++second_corner) {
            if (grid[row][second_corner] != '#'){
                continue;
            }
            if (verify_square(grid, row, first_corner, second_corner, total_rows)){
                total_squares++;
            }
        }
    }
    return total_squares;
}

// Returns the total number of squares in a single grid
int count_squares_in_grid(const std::vector<std::string>& grid){
    if (grid.empty()){
        return 0;
    }

    int rows = grid.size();
    int columns = grid[0].size();
    int total_squares;
    
    auto left_up_corners_candidates = create_candidates(grid, rows, columns);
    total_squares = calculate_possible_squares_in_grid(grid, left_up_corners_candidates, rows, columns);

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