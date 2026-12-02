#include "../common/input.hpp"
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <unordered_map>

// Idea (Greedy):
// 1) Repeating the same color consecutively gives the maximum possible step distance (6). 
//    Therefore, all occurrences of a chosen color should be grouped together.
// 2) Starting at 'r', we first consume all available 'r' instructions (each adds 6).
// 3) Whenever we must switch to a new color, we greedily pick the remaining color with the 
//    largest forward circular distance from the current color (in [1..5]). (That transition
//    consumes 1 occurrence of the chosen color, then we consume all available 'color')
// Complexity: O(N) time across all characters in the input; the greedy loop runs at most 6 times, which is O(1)), 
//    and O(1) extra space (at most 6 keys).

using Counter = std::unordered_map<char, int>;

std::map<char, int> pattern_dicc = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5}
};

// Counts how many times each valid instruction appears in the program
Counter count_instructions_in_program(const std::string& line) {
    Counter counter;
    counter.reserve(6); // only exists 6 instructions
    for (char c : line){
        if (pattern_dicc.count(c)) {
            ++counter[c];
        }
    }
    return counter;
}

int occurrences_of_instruction(const Counter& counter, char instruction) {
    auto it = counter.find(instruction);
    return (it != counter.end()) ? it->second : 0;
}

void remove_one_instruction(Counter& counter, char instruction) {
    auto it = counter.find(instruction);
    if (it != counter.end() && it->second > 0) {
        it->second--;
    }
}

// Forward circular distance in [1..6] from last_instruction to current_instruction
int calculate_distance_to_next_instruction(char last_instruction, char actual_instruction){
    int last_instruction_value = pattern_dicc.at(last_instruction);
    int actual_instruction_value = pattern_dicc.at(actual_instruction);
    int distance = ((actual_instruction_value - last_instruction_value) % 6 + 6) % 6;

    if (distance == 0) {
        distance = 6;
    }
    return distance;
}

// Distance gained by executing all remaining occurrences of current_instruction in a row
long long calculate_distance_for_intruction(Counter& counter, char current_instruction){
    int ocurrences = occurrences_of_instruction(counter, current_instruction);
    return 6LL * ocurrences;
}

// Picks the remaining instruction that maximizes the forward jump distance
char find_best_instruction(Counter& counter, char current_instruction){
    char best_intruction = '\0';
    int best_distance = -1;

    for (const auto& [intruction, _] : pattern_dicc) {
        if (counter.count(intruction)) {
            int d = calculate_distance_to_next_instruction(current_instruction, intruction);
            if (d > best_distance) {
                    best_distance = d;
                    best_intruction = intruction;
                }
            }
        }
    return best_intruction;
}

// Computes the maximum possible distance by rearranging instructions
long long calculate_rearranged_distance(Counter counter) {
    long long total_distance = 0;
    char current_instruction = 'r';

    while (!counter.empty()) {
        // Consume all consecutive occurrences of the current instruction
        total_distance += calculate_distance_for_intruction(counter, current_instruction);
        counter.erase(current_instruction);

        if (counter.empty()){
            break;
        }

        // Jump to the farthest remaining instruction in the cycle (uses 1 occurrence)
        char next_instruction = find_best_instruction(counter, current_instruction);
        total_distance += calculate_distance_to_next_instruction(current_instruction, next_instruction);
        remove_one_instruction(counter, next_instruction);
        current_instruction = next_instruction;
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
            Counter counter = count_instructions_in_program(program);
            long long distance_for_program = calculate_rearranged_distance(counter);
            std::cout << distance_for_program << '\n';
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}