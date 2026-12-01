#include "aoc.hpp"
#include <iostream>
#include <queue>
#include <unordered_map>

// "Dusty Shed"
int main() {
    std::vector<long long> input = aoc::read_numbers("day_1");

    /*
        PART 1: What do you get if you multiply together the three IDs which
                appear most often?
    */

    // frequency map
    std::unordered_map<long long, int> freq;
    for (long long num : input) {
        freq[num]++;
    }

    // use min heap to keep track of top 3 most frequent numbers
    using Pair = std::pair<int, long long>;
    std::priority_queue<Pair, std::vector<Pair>, std::greater<Pair>> min_heap;
    for (const auto &[val, count] : freq) {
        min_heap.push({count, val});
        if (min_heap.size() > 3) { // k-sized min heap
            min_heap.pop();
        }
    }

    // final answer is multiplication of everything in the min heap
    long long ans_pt1 = 1;
    while (!min_heap.empty()) {
        ans_pt1 *= min_heap.top().second;
        min_heap.pop();
    }
    std::cout << "(Part 1) Answer: " << ans_pt1 << std::endl;

    /*
        PART 2: What do you get if you multiply together the three IDs which
                appear least often?
    */

    // use max heap to keep track of top 3 least frequent numbers
    std::priority_queue<Pair> max_heap;
    for (const auto &[val, count] : freq) {
        max_heap.push({count, val});
        if (max_heap.size() > 3) { // k-sized max heap
            max_heap.pop();
        }
    }

    // final answer is multiplication of everything in the max heap
    long long ans_pt2 = 1;
    while (!max_heap.empty()) {
        ans_pt2 *= max_heap.top().second;
        max_heap.pop();
    }
    std::cout << "(Part 2) Answer: " << ans_pt2 << std::endl;
}
