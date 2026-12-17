#include <vector>
#include <string>
#include <iostream>
#include <queue>

class Solution {
public:
    std::string longestPalindrome(std::string s) {
        int const m = s.size();
        std::vector<std::vector<uint16_t>> dp(m, std::vector<uint16_t>(m, 0));

        //uint16_t dp[1001][1001];
        //std::memset(dp, 0, 1001 * (m + 1));

        for (int i = 0; i < m; ++i)
            dp[i][i] = 1;

        int max = 1;
        int left = 0;
        int right = 1;
        for (int i = 1; i < m; ++i)
        {
            for (int j = 0; j < m - i; ++j)
            {
                if (s[j] == s[j + i])
                {
                    int prevValue = dp[j + 1][j + i - 1];
                    if (prevValue == 0 && i != 1)
                    {
                        continue;
                    }

                    int value = prevValue + 2;
                    if (value > max)
                    {
                        max = value;
                        left = j;
                        right = j + i + 1;
                    }
                    dp[j][j + i] = value;
                }
            }
        }
        return std::string{ std::next(s.begin(), left), std::next(s.begin(), right) };
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.longestPalindrome("aacabdkacaa") << std::endl;

	return 0;
}