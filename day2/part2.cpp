#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

namespace {
    int waypoint_to_index(char chr) {
        switch (chr) {
            case 'r':
                return 0;
            case 'o':
                return 1;
            case 'y':
                return 2;
            case 'g':
                return 3;
            case 'b':
                return 4;
            case 'v':
                return 5;
        }
        std::unreachable();
    }
}

int main() {
    const int colors_count = 6;
    std::vector<std::size_t> counts(colors_count, 0);

    char target_color;
    while (std::cin >> target_color) {
        ++counts[waypoint_to_index(target_color)];
    }

    size_t distance = 0;
    // 'r'
    int last = 0;
    int current = 0;
    for (int i = 0; i < colors_count; ++i) {
        size_t count = counts[current];
        if (count > 0) {
            int initial_hop = current > last ? current - last : current - last + colors_count;
            distance += initial_hop + (count - 1) * colors_count;
            last = current;
        }
        // backwards order around the end
        current = (current - 1 + colors_count) % colors_count;
    }

    std::cout << distance << "\n";
}
