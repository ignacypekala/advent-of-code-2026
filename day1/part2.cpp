#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> ids{};
    int id = 0;
    while (std::cin >> id) {
        ids.push_back(id);
    }
    std::sort(ids.begin(), ids.end());
    int bot1 = -1;
    int bot1_count = INT_MAX;
    int bot2 = -1;
    int bot2_count = INT_MAX;
    int bot3 = -1;
    int bot3_count = INT_MAX;
    int contender = -1;
    int contender_count = INT_MAX;
    for (auto it = ids.begin(); it != ids.end(); ++it) {
        int id = *it;
        if (id != contender || it + 1 == ids.end()) {
            if (contender_count < bot1_count) {
                bot3 = bot2;
                bot3_count = bot2_count;
                bot2 = bot1;
                bot2_count = bot1_count;
                bot1 = contender;
                bot1_count = contender_count;
            } else if (contender_count < bot2_count) {
                bot3 = bot2;
                bot3_count = bot2_count;
                bot2 = contender;
                bot2_count = contender_count;
            } else if (contender_count < bot3_count) {
                bot3 = contender;
                bot3_count = contender_count;
            }
            contender = id;
            contender_count = 0;
        } 
        ++contender_count;
    }
    std::cout << bot1 << " " << bot2 << " " << bot3 << "\n";
    std::cout << bot1 * bot2 * bot3 << "\n";
}
