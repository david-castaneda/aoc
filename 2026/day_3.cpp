#include "aoc.hpp"
#include <iostream>
using namespace std;

// Foggy Forest
int main() {
    vector<vector<char>> input = aoc::read_char_matrix("day_3");
    int n = input.size();
    int m = input[0].size();

    /*
        PART 1: How many squares does the map contain?
    */
    int ans_pt1 = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            for (int k = 1; i + k < n && j + k < m; k++) {
                bool top_left = input[i][j] == '#';
                bool top_right = input[i][j + k] == '#';
                bool bottom_left = input[i + k][j] == '#';
                bool bottom_right = input[i + k][j + k] == '#';
                if (top_left && top_right && bottom_left && bottom_right) {
                    ans_pt1++;
                }
            }
        }
    }
    cout << "(Part one) Answer: " << ans_pt1 << endl;

    /*
      PART 2: How many squares does the map contain allowing for rotation?
    */
    auto is_tree = [&](int r, int c) {
        return r >= 0 && r < n && c >= 0 && c < m && input[r][c] == '#';
    };
    int ans_pt2 = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            // (dr, dc) = the step from this corner to the next one
            for (int dr = 0; dr < n; dr++) {
                for (int dc = 1; dc < m; dc++) {
                    // the other side is the same step turned 90°: (dc, -dr)
                    bool a = is_tree(i, j);
                    bool b = is_tree(i + dr, j + dc);
                    bool d = is_tree(i + dc, j - dr);
                    bool c = is_tree(i + dr + dc, j + dc - dr);
                    if (a && b && c && d) {
                        ans_pt2++;
                    }
                }
            }
        }
    }
    cout << "(Part two) Answer: " << ans_pt2 << endl;
}
