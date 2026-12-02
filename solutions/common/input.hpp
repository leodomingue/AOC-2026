#pragma once
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

// Reads all non-empty lines from the file whose path is given as argv[1]
// - Strips trailing '\r' so CRLF files work transparently
// - Skips blank lines on purpose
// - Throws std::runtime_error if the argument is missing or the file cannot be opened, so callers can report a clear error

inline std::vector<std::string> read_lines(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Can't open the file: " + path);
    }

    std::vector<std::string> lines;
    std::string line;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            lines.push_back(line);
        }
    }

    return lines;
}
