#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    std::vector<int> waypoints{'r', 'o', 'y', 'g', 'b', 'v'};
    int modulo = waypoints.size();

    int distance = 0;
    int current = 0; // 'r'
    char target_color;
    while (std::cin >> target_color) {
        auto target_color_it = std::find(waypoints.begin(), waypoints.end(), target_color);
        int target = std::distance(waypoints.begin(), target_color_it);
        int hop = target > current ? target - current : target - current + modulo;
        distance += hop;
        current = target;
    }
    std::cout << distance << "\n";
}
