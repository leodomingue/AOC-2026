#include "../common/input.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <queue>
#include <algorithm>

// Idea:
// 1) Model the microwave display as a state graph where each node is a displayed integer and directed edges correspond to pressing any available button
// 2) Run a Breadth-First Search from 0 using a visited set (`seen`) to guarantee each reachable number is discovered in the minimum number of presses and never processed twice
// 3) For Part 1, stop expanding states once depth reaches 3 presses.
// Complexity: O(B^3) time and O(B^3) space in the worst case, where B is the number of buttons an

// Supported button operations on the microwave
enum class ButtonKind {
    Append, Multiply, Divide, Replace, Octal, Backspace
};

// Represents a parsed button and its associated operand(s)
struct Button {
    ButtonKind kind;
    int num = 0; // Operand for Append, Multiply, and Divide
    char from = 0; // Target digit to replace (Replace only)
    char to = 0; // Replacement digit (Replace only)
};

// Parses the inner token of a single button (e.g.: "*9", "1->9", "oct") into a Button struct
static Button parse_button_content(const std::string& button_content_string) {
    Button b;

    if (button_content_string == "oct"){
        b.kind = ButtonKind::Octal;
        return b;
    }

    if (button_content_string == "bksp"){
        b.kind = ButtonKind::Backspace;
        return b;
    }

    if (button_content_string[0] == '*'){
        b.kind = ButtonKind::Multiply;
        b.num = std::stoi(button_content_string.substr(1));
        return b;
    }

    if (button_content_string[0] == '/'){
        b.kind = ButtonKind::Divide;
        b.num = std::stoi(button_content_string.substr(1));
        return b;
    }

    //replace case
    std::size_t arrow = button_content_string.find("->");
    if (arrow != std::string::npos) {
        b.kind = ButtonKind::Replace;
        b.from = button_content_string[0];
        b.to = button_content_string[arrow + 2];
        return b;
    }

    //append case
    b.kind = ButtonKind::Append;
    b.num = std::stoi(button_content_string);
    return b;
}

// Extracts all bracketed button definitions [...] from a single input line
std::vector<Button> parse_buttons_from_line(const std::string& line) {
    std::vector<Button> buttons_vector;
    std::size_t pos = 0;

    while (pos < line.size()) {
        std::size_t open_pos = line.find('[', pos);
        if (open_pos == std::string::npos) {
            break;
        }

        std::size_t close_pos = line.find(']', open_pos + 1);
        std::string content = line.substr(open_pos + 1, close_pos - open_pos - 1);

        buttons_vector.push_back(parse_button_content(content));

        pos = close_pos + 1;
    }
    return buttons_vector;
}

// Extracts all bracketed button definitions [...] from a single input line
int apply_button(int current, const Button& b) {
    switch (b.kind) {

        case ButtonKind::Append: {
            std::string s = std::to_string(current) + std::to_string(b.num);
            return std::stoi(s);
        }

        case ButtonKind::Multiply:
            return current * b.num;

        case ButtonKind::Divide:
            return current / b.num;

        case ButtonKind::Backspace:
            return current / 10;

        case ButtonKind::Replace: {
            std::string s = std::to_string(current);
            std::replace(s.begin(), s.end(), b.from, b.to);
            return std::stoi(s);
        }

        case ButtonKind::Octal: {
            if (current == 0){
                return 0;
            }

            std::string oct;
            int temp = current;

            while (temp > 0) {
                oct = std::to_string(temp % 8) + oct;
                temp /= 8;
            }
            return std::stoi(oct);
        }
    }
    return current;

}

// Part 1: Returns the sum of all distinct values reachable in at most max_presses button presses
int create_and_resolve_BFS(const std::vector<Button>& buttons, int max_presses = 3) {
    std::set<int> seen;
    std::queue<std::pair<int, int>> q;

    seen.insert(0);
    q.push({0, 0});

    while (!q.empty()){
        auto [current_value, presses] = q.front();
        q.pop();

        if (presses == max_presses){
            continue;
        }

        for (const auto& b : buttons) {
            int m = apply_button(current_value, b);
            if (seen.insert(m).second) {
                q.push({m, presses + 1});
            }
        }
    }

    int total = 0;
    for (auto value: seen){
        total += value;
    }
    return total;

}


int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>\n";
        return 1;
    }

    try {
        std::vector<std::string> lines = read_lines(argv[1]); 
        std::vector<Button> buttons = parse_buttons_from_line(lines[0]);
        int result = create_and_resolve_BFS(buttons, 3);
        std::cout << "Result: " << result << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}