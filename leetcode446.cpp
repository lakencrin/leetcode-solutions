#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>

// leetcode 446. Arithmetic Slices II - Subsequence
class Solution {
public:
    int numberOfArithmeticSlices(std::vector<int>& nums) {
        int const numCount = static_cast<int>(nums.size());
        int count = 0;

        std::vector<std::unordered_map<int, int>> dp;
        dp.resize(numCount);

        for (int i = 1; i < numCount; ++i)
        {
            for (int j = 0; j < i; ++j)
            {
                int diff = nums[i] - nums[j];
                int value = 1 + dp[j][diff];
                dp[i][diff] += value;
                count += value - 1;
            }
        }

        return count;
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.numberOfArithmeticSlices(std::vector<int>{ 1, 2, 3 }) << std::endl;
    std::cout << s.numberOfArithmeticSlices(std::vector<int>{ 1, 2, 3, 5, 3, 4 }) << std::endl;
    std::cout << s.numberOfArithmeticSlices(std::vector<int>{ 2, 4, 6, 8, 10 }) << std::endl;
    std::cout << s.numberOfArithmeticSlices(std::vector<int>{ 7, 7, 7, 7 }) << std::endl;
    std::cout << s.numberOfArithmeticSlices(std::vector<int>{ 7, 7, 7 }) << std::endl;
    std::cout << s.numberOfArithmeticSlices(std::vector<int>{ 7, 7, 7, 7, 7 }) << std::endl;
    std::cout << s.numberOfArithmeticSlices(std::vector<int>{ 2, 4, 4, 6, 6, 6, 6 }) << std::endl;
	return 0;
}
