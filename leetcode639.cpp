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

// leetcode 639. Decode Ways II

class Solution
{
public:
    static constexpr int MOD_VALUE = 1'000'000'007ull;
    static int mod(uint64_t value)
    {
        return value % MOD_VALUE;
    }

    int numDecodings(const std::string& s)
    {
        int prev2 = 0;
        int prev1 = 1;

        for (int index = s.size() - 1; index >= 0; --index)
        {
            size_t doubleCount = 0;
            size_t singleCount = 0;
            
            char curChar = s[index];
            char prevChar = index + 1 < s.size() ? s[index + 1] : 0;

            if (curChar == '*')
            {
                singleCount = 9;
                if (prevChar)
                {
                    if (prevChar == '*')
                        doubleCount = 15;
                    else if (prevChar <= '6')
                        doubleCount = 2;
                    else
                        doubleCount = 1;
                }
            }
            else if (curChar != '0')
            {
                singleCount = 1;
                if (prevChar)
                {
                    if (curChar == '1')
                    {
                        if (prevChar == '*')
                            doubleCount = 9;
                        else
                            doubleCount = 1;
                    }
                    else if (curChar == '2')
                    {
                        if (prevChar == '*')
                            doubleCount = 6;
                        else if (prevChar <= '6')
                            doubleCount = 1;
                    }
                }
            }

            int val = mod(prev1 * singleCount + prev2 * doubleCount);
            prev2 = prev1;
            prev1 = val;
        }

        return prev1;
    }
};

int main(int argc, char* argv[])
{
    std::cout << Solution{}.numDecodings("1*") << std::endl;
    std::cout << Solution{}.numDecodings("2*") << std::endl;
    std::cout << Solution{}.numDecodings("1*6") << std::endl;
    std::cout << Solution{}.numDecodings("***********") << std::endl;

    return 0;
}
