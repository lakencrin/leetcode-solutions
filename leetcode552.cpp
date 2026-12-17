#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <regex>
#include <array>

// leetcode 552. Student Attendance Record II


uint64_t mod(uint64_t v)
{
    return v % 1'000'000'007;
}

class Solution {
public:
    int checkRecord(int n) {
        std::array<size_t, 7> prev{ 1, 1, 0, 0, 0, 0, 1 };
        std::array<size_t, 7> curr{};

        for (int i = 1; i < n; ++i)
        {
            curr[0] = mod(prev[0] + prev[1] + prev[2]);
            curr[1] = prev[0];
            curr[2] = prev[1];

            curr[6] = mod(prev[0] + prev[1] + prev[2]);

            curr[3] = mod(prev[6] + prev[3] + prev[4] + prev[5]);
            curr[4] = mod(prev[6] + prev[3]);
            curr[5] = prev[4];

            curr.swap(prev);
        }

        uint64_t total = 0;
        for (int i = 0; i < 7; ++i)
            total += prev[i];

        return static_cast<int>(mod(total));
    }
};

int main(int argc, char* argv[])
{
    std::cout << Solution{}.checkRecord(2) << std::endl;
    std::cout << Solution{}.checkRecord(1) << std::endl;
    std::cout << Solution{}.checkRecord(3) << std::endl;
    std::cout << Solution{}.checkRecord(4) << std::endl;
    std::cout << Solution{}.checkRecord(5) << std::endl;
    std::cout << Solution{}.checkRecord(50) << std::endl;
    std::cout << Solution{}.checkRecord(10101) << std::endl;
    return 0;
}
