#include "../common/input.hpp"
#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

// Idea:
// 1) Count each id in an unordered_map<id, count> -> O(N)
// 2) Scan the map with a max-heap of fixed size k (In this case, k = 3) -> O(M log k) = O(Distinct ids log 3)
// Once the heap fills up, the most frequent entry is evicted so we keep the k least common ids using only O(k) extra memory.
// 3) Finally, multiply the k least frequent IDs together -> O(k) time
// Total: O(N + M log k); with k = 3 fixed, ~O(N) time and O(M) space (where M = distinct IDs)

using Counter = std::unordered_map<int, int>;

// Parses each line as an int id and counts occurrences in a single pass
// Complexity: O(N), where N = number of lines of the .txt file.
Counter count_ids(const std::vector<std::string>& lines) {
    Counter counter;
    counter.reserve(lines.size());
    for (const std::string& line : lines){
        ++counter[std::stoi(line)]; // parse + increment the actual occurence
    }
    return counter;
}


// Returns the bottom-k ids ordered from least to most frequent
std::vector<int> bottom_k(const Counter& counter, std::size_t k) {
    using Entry = std::pair<int, int>;  // (count, id)

    // Max-heap ordered by count (largest frequency stays at the top for fast eviction)
    std::priority_queue<Entry, std::vector<Entry>, std::less<Entry>> heap;

    for (const auto& [id, count] : counter) {
        // Flip to (count, id) so std::less orders the max-heap by frequency first
        heap.emplace(count, id);
        if (heap.size() > k) {
            heap.pop();
        }
    }

    std::vector<int> result;
    result.reserve(heap.size());

    while (!heap.empty()) {
        result.push_back(heap.top().second);
        heap.pop();
    }

    std::reverse(result.begin(), result.end());   // least frequent first
    return result;
}


long long multiply_ids(const std::vector<int>& ids) {
    long long product = 1;
    for (int id : ids) {
        product *= id;
    }
    return product;
}


int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    try {
        std::vector<std::string> lines = read_lines(argv[1]);
        Counter counter = count_ids(lines);
        std::vector<int> bottom3_ids = bottom_k(counter, 3);
        long long result = multiply_ids(bottom3_ids);

        std::cout << result << '\n';
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}