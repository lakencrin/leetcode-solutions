#include <vector>
#include <iostream>
#include <queue>

// leetcode 316. Remove Duplicate Letters
class Solution {
public:
    std::string removeDuplicateLetters(std::string s)
    {
        char minChar = 'z';
        int charMap[26]{};
        int presented[26]{};
        for (char c : s)
        {
            minChar = std::min(c, minChar);
            ++charMap[c - 'a'];
        }

        std::string result{ s[0] };
        --charMap[s[0] - 'a'];
        presented[s[0] - 'a'] = 1;

        std::queue<char> q;

        for (int i = 1; i < s.size(); ++i)
        {
            char const c = s[i];
            char const cIndex = c - 'a';
            if (presented[cIndex])
            {
                --charMap[cIndex];
                continue;
            }

            char const b = result.back();
            char const bIndex = b - 'a';


            while (result.size())
            {
                char const b = result.back();
                char const bIndex = b - 'a';
                if (c < b && charMap[bIndex] > 0)
                {
                    presented[bIndex] = 0;
                    result.pop_back();
                }
                else break;
            }

            result.push_back(c);
            presented[cIndex] = 1;
            --charMap[cIndex];
        }

        return result;
    }
};


int main()
{
    Solution s;
    //std::cout << s.removeDuplicateLetters("bcabc") << std::endl;
    std::cout << s.removeDuplicateLetters("cbacdcbc") << std::endl;
    return 0;
}