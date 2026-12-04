#include <cctype>
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int min_program_length(std::string& barcode) {
    std::vector<char> program;
    program.reserve(barcode.size());

    for (size_t prefix_len = 1; prefix_len < barcode.size(); ++prefix_len) {
        size_t i = 0;
        while (i < prefix_len) {
            program[i] = barcode[i];
            ++i;
        }

        bool correct = true;
        while (i < barcode.size()) {
            size_t program_pos = i % prefix_len;
            if (program[program_pos] == '?') {
                program[program_pos] = barcode[i];
            } else if (program[program_pos] != barcode[i] && barcode[i] != '?') {
                correct = false;
                break;
            }
            ++i;
        }
        if (correct) {
            return prefix_len;
        }
    }
    std::unreachable();
}

int main() {
    std::string barcode;
    char c;
    while (std::cin >> c) {
        if (!std::isspace(c)) {
            barcode.push_back(c);
        }
    }

    std::cout << min_program_length(barcode) << "\n";
}
