#include <vector>
#include <algorithm>
#include <iostream>
#include <string>
#include <map>

using std::string;

class Solution {
public:
    string minWindow(string s, string t) {
        if (s.size() < t.size())
            return {};

        int leftIndex = 0;
        int rightIndex = 0;

        std::map<char, int> cmap;
        for (char c : t)
            cmap[c]++;
        int count = cmap.size();

        int minLength = 100001;
        int startIndex = -1;

        while (true)
        {
            int const currentLength = rightIndex - leftIndex;
            if (leftIndex + t.size() <= rightIndex)
            {
                // bool flag = true;
                // for (auto& pair : cmap)
                //     if (pair.second > 0)
                //     {
                //         flag = false;                
                //         break;
                //     }
                bool flag = count == 0 && (rightIndex - leftIndex) < minLength;
                if (flag)
                {
                    if (currentLength < minLength)
                    {
                        minLength = currentLength;
                        startIndex = leftIndex;
                        if (minLength == t.size())
                            break;
                    }

                    const char leftChar = s[leftIndex];
                    auto cmapIter = cmap.find(leftChar);
                    if (cmapIter != cmap.end())
                    {
                        ++(cmapIter->second);
                        if (cmapIter->second == 1)
                            ++count;
                    }
                    ++leftIndex;
                    continue;
                }
                else if (rightIndex == s.size())
                    break;
            }

            if (rightIndex != s.size())
            {
                char const c = s[rightIndex];
                auto cmapIter = cmap.find(c);
                if (cmapIter != cmap.end())
                {
                    --(cmapIter->second);
                    if (cmapIter->second == 0)
                        --count;
                }
                ++rightIndex;
            }


        }

        return startIndex != -1 ? s.substr(startIndex, minLength) : std::string{};
    }
};


int main()
{
    Solution s;

    std::string input = "ADOBECODEBANC";
    std::string t = "ABC";
    
    //std::string input = "aa";
    //std::string t = "aa";

    std::string result = s.minWindow(input, t);
    
    std::cout << result << std::endl;

    return 0;
}