#include <vector>
#include <string>
#include <iostream>

class Solution {
public:
    int minDistance(std::string word1, std::string word2)
    {
        uint16_t dp[501][501];
        std::memset(dp, 0, sizeof(dp));

        int const s1 = word1.size();
        int const s2 = word2.size();

        for (int i = s1 - 1; i >= 0; --i)
        {
            for (int j = s2 - 1; j >= 0; --j)
            {
                if (word1[i] == word2[j])
                    dp[i][j] = dp[i + 1][j + 1];
                else
                {
                    dp[i][j] = 1 + std::min({
                        dp[i + 1][j + 1],
                        dp[i + 1][j],
                        dp[i][j + 1],
                        });
                }
            }
        }
        return dp[0][0];
    }
};


int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.minDistance("horse", "ros") << std::endl;
    std::cout << s.minDistance("intention", "execution") << std::endl;
	return 0;
}