#include <algorithm>
#include <cstddef>
#include <format>
#include <iostream>
#include <string>
#include <vector>
int main() {
    std::vector<std::vector<bool>> trees;
    size_t rows = 0;
    size_t cols = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<bool> row(line.size());
        for (cols = 0; cols < line.size(); ++cols) {
            row[cols] = line[cols] == '#';
        }
        trees.push_back(row);
        ++rows;
    }
    size_t squares = 0;
    // (i, j) is the bottom left square (before rotation)
    for (size_t i = 1; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            if (trees[i][j]) {
                for (size_t side = 2; side < std::min(i + 1, cols - j) + 1; ++side) {
                    // Clock-wise rotations around (i, j) in the 
                    // range of [0deg, 90deg) are considered.
                    size_t under_90_deg = side - 1;
                    size_t bottom_right_fits = rows - i - 1;
                    size_t top_right_fits = cols - j - 1;
                    size_t max_rot = std::min({under_90_deg, bottom_right_fits, top_right_fits});
                    std::cout << std::format("({}, {}): side = {}, max_rot = {} (min({}, {}, {}))\n", i, j, side, max_rot, under_90_deg, bottom_right_fits, top_right_fits);
                    for (size_t rot = 0; rot <= max_rot; ++rot) {
                        std::pair<size_t, size_t> bottom_right = {i + rot, j + (side - 1) - rot};
                        std::pair<size_t, size_t> top_left = {i - (side - 1) + rot, j + rot};
                        std::pair<size_t, size_t> top_right = {i - (side - 1) + rot, j + (side - 1) + rot};
                        std::cout << std::format("br: ({}, {}), tl: ({}, {}), tr: ({}, {})\n",
                                bottom_right.first, bottom_right.second,
                                top_left.first, top_right.second,
                                top_right.first, top_right.second);
                        if (trees[bottom_right.first][bottom_right.second] 
                            && trees[bottom_right.first][bottom_right.second] 
                            && trees[top_right.first][top_right.second]) {
                            ++squares;
                        }
                        std::cout << "\n";
                    }
                }
            }
        }
    }
    std::cout << squares << "\n";
} 
