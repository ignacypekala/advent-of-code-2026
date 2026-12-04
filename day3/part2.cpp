#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>
int main() {
    std::vector<std::vector<bool>> trees;
    int rows = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<bool> row(line.size());
        for (size_t cols = 0; cols < line.size(); ++cols) {
            row[cols] = line[cols] == '#';
        }
        trees.push_back(row);
        ++rows;
    }
    int cols = trees.size() > 0 ? trees[0].size() : 0;

    int squares = 0;
    // (i, j) is the bottom left square (before rotation)
    for (int i = 1; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (trees[i][j]) {
                // i - shift_1 >= 0 (northernmost point)
                // and
                // shift_1 > 0 (symmetrical when either is 0 and 0x0 is illegal)
                for (int shift_1 = 1; shift_1 <= i; ++shift_1) {
                    // i + shift_2 < rows (southernmost point)
                    // and
                    // j + shift_1 + shift_2 < cols (easternmost point)
                    int max_shift_2 = std::min(rows - i, cols - j - shift_1);
                    for (int shift_2 = 0; shift_2 < max_shift_2; ++shift_2) {
                        bool bottom_left = trees[i][j];
                        bool top_left = trees[i - shift_1][j + shift_2];
                        bool top_right = trees[i - shift_1 + shift_2][j + shift_1 + shift_2];
                        bool bottom_right = trees[i + shift_2][j + shift_1];
                        if (bottom_left && top_left && top_right && bottom_right) {
                            squares += 1;
                        }
                    }
                }
            }
        }
    }
    std::cout << squares << "\n";
} 
