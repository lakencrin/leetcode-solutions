#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>

class Solution {
public:
    int maxCoins(std::vector<int>& nums) {
        
        int const size = nums.size() + 2;

        std::vector<int> matrixNumbers{ 1 };
        matrixNumbers.reserve(size);
        std::copy(nums.begin(), nums.end(), std::back_inserter(matrixNumbers));
        matrixNumbers.push_back(1);

        std::vector<std::vector<int>> dp(size, std::vector<int>(size, 0));

        for (int i = 2; i < size; ++i)
        {
            for (int row = 0; row < size - i; ++row)
            {
                int col = row + i;
                int val = 0;
                for (int j = row + 1; j < col; ++j)
                {
                    int cur = dp[row][j] + dp[j][col] + matrixNumbers[row] * matrixNumbers[j] * matrixNumbers[col];
                    val = std::max(val, cur);
                }
                dp[row][col] = val;
            }
        }

        return dp[0][size - 1];
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.maxCoins(std::vector<int>{ 3, 1, 5, 8 }) << std::endl;
    std::cout << s.maxCoins(std::vector<int>{ 1, 5 }) << std::endl;

	return 0;
}