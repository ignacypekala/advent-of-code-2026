#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> ids{};
    int id = 0;
    while (std::cin >> id) {
        ids.push_back(id);
    }
    std::sort(ids.begin(), ids.end());
    int top1 = -1;
    int top1_count = 0;
    int top2 = -1;
    int top2_count = 0;
    int top3 = -1;
    int top3_count = 0;
    int contender = -1;
    int contender_count = 0;
    for (auto it = ids.begin(); it != ids.end(); ++it) {
        int id = *it;
        if (id != contender) {
            if (contender_count > top1_count || it + 1 == ids.end()) {
                top3 = top2;
                top3_count = top2_count;
                top2 = top1;
                top2_count = top1_count;
                top1 = contender;
                top1_count = contender_count;
            } else if (contender_count > top2_count) {
                top3 = top2;
                top3_count = top2_count;
                top2 = contender;
                top2_count = contender_count;
            } else if (contender_count > top3_count) {
                top3 = contender;
                top3_count = contender_count;
            }
            contender = id;
            contender_count = 0;
        } 
        ++contender_count;
    }
    std::cout << top1 * top2 * top3 << "\n";
}
