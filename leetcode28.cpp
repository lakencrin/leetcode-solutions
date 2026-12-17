#include <vector>
#include <algorithm>
#include <iostream>
#include <string>

using std::string;

class Solution {
public:
    int strStr(string haystack, string needle) {
        auto const endIter = haystack.end() - needle.size() + 1;
        for (auto hIter = haystack.begin(); hIter < endIter; ++hIter)
        {
            auto nIter = needle.begin();
            bool goNext = false;

            auto localIter = hIter;
            while (true)
            {
                if (nIter == needle.end())
                    break;
                if (localIter == haystack.end())
                {
                    goNext = true;
                    break;
                }

                char const nChar = *nIter;
                char const localChar = *localIter;
                if (nChar != localChar)
                {
                    goNext = true;
                    break;
                }

                ++nIter;
                ++localIter;
            }
            if (goNext)
                continue;

            return std::distance(haystack.begin(), hIter);
        }
        return -1;
    }
};

int main()
{
    Solution s;
    std::string haystack = "xermocha";
    std::string needle = "mochax";

    int result = s.strStr(haystack, needle);
    std::cout << result << std::endl;

    return 0;
}