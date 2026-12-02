#include "aoc.hpp"
#include <iostream>
#include <unordered_map>

// Fulminating Farmland
int main() {
    std::string input = aoc::read_string("day_2");

    std::unordered_map<char, int> waypoints = {{'r', 1}, {'o', 2}, {'y', 3},
                                               {'g', 4}, {'b', 5}, {'v', 6}};

    /*
       PART 1: Starting at a red waypoint, what distance would the program cause
       the robot to travel?
   */
    int ans_pt1 = 0;
    char cur = 'r'; // initial robot position

    for (char next : input) {
        if (cur == next) {
            // fixed wrap around
            ans_pt1 += waypoints.size();
        } else if (waypoints[cur] < waypoints[next]) {
            ans_pt1 += waypoints[next] - waypoints[cur];
        } else {
            // dynamic wrap around
            ans_pt1 += waypoints[next] + (waypoints.size() - waypoints[cur]);
        }
        cur = next;
    }

    std::cout << "(Part 1) Answer: " << ans_pt1 << std::endl;

    /*
         PART 2: What distance would the rearranged program cause the robot to
                travel?
     */

    // Build a frequency map so we have O(1) access to letters remaining
    std::unordered_map<char, int> freq;
    for (char c : input) {
        freq[c]++;
    }

    // Disclaimer: This is a clever trick i came up with after thinking really
    // hard about it. Essentially we try to take the next highest available
    // letter which would be the reverse of the pattern given "roygbv". Since
    // the problem states we start at 'r' we keep it in the original starting
    // position and reverse the remaining available characters. This should
    // yield the next possible longest move. I'm keeping this trick here
    // since it's pretty quirky and provides a very good runtime.
    std::string reverse_order_starting_from_r = "rvbgyo";

    int ans_pt2 = 0;
    char prev = 'r'; // initial robot position

    for (char c : reverse_order_starting_from_r) {
        if (!freq.contains(c)) {
            continue; // skip any character not in the input
        }
        while (freq[c] > 0) {
            if (c == prev) {
                // fixed wrap around
                ans_pt2 += waypoints.size();
            } else if (waypoints[c] < waypoints[prev]) {
                // dynamic wrap around
                ans_pt2 += waypoints[c] + (waypoints.size() - waypoints[prev]);
            } else {
                ans_pt2 += waypoints[c] - waypoints[prev];
            }
            freq[c]--;
            prev = c;
        }
    }

    std::cout << "(Part 2) Answer: " << ans_pt2 << std::endl;
}