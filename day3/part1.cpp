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
    // (i, j) is the bottom left square
    for (size_t i = 1; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            if (trees[i][j]) {
                for (size_t side = 2; side < std::min(i + 1, cols - j) + 1; ++side) {
                    if (trees[i - (side - 1)][j] && trees[i][j + (side - 1)] && trees[i - (side - 1)][j + (side - 1)]) {
                        ++squares;
                    }
                }
            }
        }
    }
    std::cout << squares << "\n";
} 
