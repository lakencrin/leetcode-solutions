#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>

// leetcode 516. Longest Palindromic Subsequence
class Solution {
public:
    int longestPalindromeSubseq(std::string s) {
        //int dp[1001][1001]{};
        //std::vector<std::vector<int>> dp(s.size() + 1, std::vector<int>(s.size() + 1, 0));
        std::vector<int> prevLastDiag(s.size(), 0);
        std::vector<int> lastDiag(s.size(), 1);
        std::vector<int> diag(s.size(), 0);

        for (int i = 1; i < s.size(); ++i)
        {
            for (int j = 0; j < s.size() - i; ++j)
            {
                if (s[j] == s[j + i])
                {
                    diag[j] = prevLastDiag[j + 1] + 2;
                }
                else
                    diag[j] = std::max(lastDiag[j], lastDiag[j + 1]);
            }

            prevLastDiag.swap(lastDiag);
            lastDiag.swap(diag);
        }
        return lastDiag[0];
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.longestPalindromeSubseq("bbbab") << std::endl;
    std::cout << s.longestPalindromeSubseq("cbbd") << std::endl;
	return 0;
}
