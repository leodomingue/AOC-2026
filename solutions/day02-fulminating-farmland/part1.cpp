#include "../common/input.hpp"
#include <iostream>
#include <map>
#include <string>
#include <vector>

// Idea:
// 1) Map each of the 6 colors/waypoints ('r', 'o', 'y', 'g', 'b', 'v') to an index in [0..5] 
//    representing positions on a circular track of length 6.
// 2) Starting at 'r' (index 0) for each program, compute the forward circular distance to the next instruction in [1..6] 
//    (repeating the same color requires a full loop of 6)
// 3) Accumulate the step distances across the entire program string.
// Total: O(N) time across all characters in the input and O(1) extra space.


std::map<char, int> pattern_dicc = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
};

// Returns the forward circular distance in [1..6] from last_instruction to current_instruction
int calculate_distance_to_next_instruction(char last_instruction, char actual_instruction){
    int last_instruction_value = pattern_dicc.at(last_instruction);
    int actual_instruction_value = pattern_dicc.at(actual_instruction);
    int distance = ((actual_instruction_value - last_instruction_value) % 6 + 6) % 6;

    if (distance == 0) {
        distance = 6;
    }
    return distance;
}

// Computes total distance for a single program line starting from 'r'
long long calculate_total_distance_for_program(const std::string& line){
    long long total_distance = 0;
    char last_instruction = 'r';

    for (char c : line){
        total_distance += calculate_distance_to_next_instruction(last_instruction, c);
        last_instruction = c;
    }

    return total_distance;

}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    try {
        std::vector<std::string> lines = read_lines(argv[1]);
        for (const auto& program : lines) {
            long long distance_for_program = calculate_total_distance_for_program(program);
            std::cout << distance_for_program << '\n';
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}