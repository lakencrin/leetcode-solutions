#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>

// leetcode 343. Integer Break

class Solution {
public:
    int integerBreak(int n)
    {
        if (n == 2)
            return 1;
        if (n == 3)
            return 2;

        int dp[59];
        dp[1] = 1;
        dp[2] = 2;
        dp[3] = 3;
        
        for (int i = 4; i <= n; ++i)
        {
            int curMax = 0;
            for (int j = 1; j < i; ++j)
            {
                int left = j;
                int right = i - left;
                curMax = std::max(curMax, dp[left] * dp[right]);
            }

            dp[i] = curMax;
        }
        return dp[n];
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.integerBreak(2) << std::endl;
    std::cout << s.integerBreak(10) << std::endl;
    std::cout << s.integerBreak(8) << std::endl;
    std::cout << s.integerBreak(18) << std::endl;
    std::cout << s.integerBreak(25) << std::endl;
	return 0;
}
