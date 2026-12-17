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

// leetcode 664. Strange Printer

class Solution {
public:
    static constexpr int dpSize = 101 * 101;
    //int dp[101][101];
    int dp[dpSize]{};
    std::string s;

    int strangePrinter(std::string s)
    {
        std::memset(dp, 0, sizeof(dp));
        this->s.swap(s);
        return recurse(0, this->s.size() - 1);
    }

    int recurse(int left, int right)
    {
        if (left > right)
            return 0;
        int index = left * 101 + right;
        if (dp[index] != 0)
            return dp[index];

        int value = 1 + recurse(left, right - 1);
        for (int i = left; i < right; ++i)
        {
            if (s[i] == s[right])
                value = std::min(value, recurse(i + 1, right - 1) + recurse(left, i));
        }

        return dp[index] = value;
    }

};

int main(int argc, char* argv[])
{
    std::cout << Solution{}.strangePrinter("aabab") << std::endl;
    std::cout << Solution{}.strangePrinter("asfgaabh") << std::endl;
    std::cout << Solution{}.strangePrinter("abc") << std::endl;
    std::cout << Solution{}.strangePrinter("aaabbb") << std::endl;
    std::cout << Solution{}.strangePrinter("aba") << std::endl;
    std::cout << Solution{}.strangePrinter("abcba") << std::endl;
    std::cout << Solution{}.strangePrinter("asfgaabhacbb") << std::endl;

    return 0;
}
