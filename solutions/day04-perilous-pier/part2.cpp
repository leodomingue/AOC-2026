#include "../common/input.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <set>

// Idea:
// Same idea as Part 1, except we first concatenate all input lines into a single continuous barcode and then find its minimal repeating period p in [1..N].
// Complexity: O(N^2) time in the worst case (where N is the total combined length of all lines), and O(N) space to store the unified barcode.

// Checks whether the barcode is compatible with a repeating pattern of length period_length
bool is_period_compatible(const std::string& barcode, const int barcode_length, const int period_length){

    // Check each residue class modulo period_length
    for (int offset = 0; offset < period_length; ++offset){
        // Tracks the first concrete (non-'?') character seen in this residue class
        char expected_char = '?';

        for (int barcode_index = offset; barcode_index < barcode_length; barcode_index += period_length){
            if (barcode[barcode_index] == '?'){
                continue;
            }

            if (expected_char == '?'){
                expected_char= barcode[barcode_index];
            }
            else if (expected_char != barcode[barcode_index]){
                return false;
            }
        }
    }
    return true;

}

// Returns the length of the shortest repeating pattern capable of producing the barcode
int calculate_minimal_instructions_to_barcode(const std::string& barcode){
    int barcode_length = barcode.size();

    if (barcode_length == 0){
        return 0;
    }
    
    for (int candidate_period = 1; candidate_period <= barcode_length; ++candidate_period){
        if (is_period_compatible(barcode, barcode_length, candidate_period)){
            return candidate_period;
        }
    }

    return barcode_length;
}

std::string create_unique_barcode(std::vector<std::string> lines){
    std::string giant_barcode;
    for (const auto& barcode_line : lines) {
        giant_barcode += barcode_line;
    }
    return giant_barcode;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    try {
        int total_instructions = 0;
        std::vector<std::string> lines = read_lines(argv[1]);
        std::string giant_barcode = create_unique_barcode(lines);
        total_instructions = calculate_minimal_instructions_to_barcode(giant_barcode);
        std::cout << "Total instructions: " << total_instructions << '\n';
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}