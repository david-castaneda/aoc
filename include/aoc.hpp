#pragma once

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// AOC_INPUT_DIR and AOC_YEAR are set per target by CMakeLists.txt.
// read_input("day_1") -> contents of inputs/<year>/day_1.txt

// Fallbacks so the editor can analyze this header on its own;
// real builds always get the values from CMake.
#ifndef AOC_INPUT_DIR
#define AOC_INPUT_DIR "inputs"
#endif
#ifndef AOC_YEAR
#define AOC_YEAR "unknown"
#endif

namespace aoc {

inline std::string input_path(const std::string &name) {
    return std::string(AOC_INPUT_DIR) + "/" + AOC_YEAR + "/" + name + ".txt";
}

// Whole file as one string.
inline std::string read_input(const std::string &name) {
    std::ifstream in(input_path(name));
    if (!in)
        throw std::runtime_error("can't open " + input_path(name));
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

// Whole file as one string, with leading/trailing whitespace (e.g. the final
// newline) stripped. Handy for single-line inputs.
inline std::string read_string(const std::string &name) {
    std::string s = read_input(name);
    const char *ws = " \t\r\n";
    auto first = s.find_first_not_of(ws);
    if (first == std::string::npos)
        return "";
    auto last = s.find_last_not_of(ws);
    return s.substr(first, last - first + 1);
}

// One entry per line (trailing newline doesn't add an empty entry).
inline std::vector<std::string> read_lines(const std::string &name) {
    std::istringstream in(read_input(name));
    std::vector<std::string> lines;
    for (std::string line; std::getline(in, line);)
        lines.push_back(line);
    return lines;
}

// Every whitespace-separated number in the file.
inline std::vector<long long> read_numbers(const std::string &name) {
    std::istringstream in(read_input(name));
    std::vector<long long> nums;
    for (long long x; in >> x;)
        nums.push_back(x);
    return nums;
}

inline std::vector<std::vector<char>>
read_char_matrix(const std::string &name) {
    std::vector<std::string> input(read_lines(name));

    int cols = input.size();
    int rows = input[0].length();
    std::vector<std::vector<char>> m(cols, std::vector<char>(rows, '.'));

    int i = 0;
    int j = 0;
    for (std::string line : input) {
        for (char c : line) {
            m[i][j] = c;
            j++;
        }
        j = 0;
        i++;
    }

    return m;
}

} // namespace aoc