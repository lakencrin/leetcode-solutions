#include <vector>
#include <algorithm>
#include <iostream>
#include <set>
#include <map>
#include <deque>
#include <queue>

class Solution {
public:
    void reverseString(std::string& s)
    {
        auto left = s.begin();
        auto right = std::prev(s.end());
        while (static_cast<char>(*right) == 0x20)
            std::advance(right, -1);

        std::reverse(left, std::next(right));
    }

    std::string reverseWords(std::string s) {
        reverseString(s);

        auto left = s.begin();
        auto right = s.begin();
        
        int charCount = 0;
        int spaceCount = 0;
        while (true)
        {
            if (right == s.end() || static_cast<char>(*right) == 0x20)
            {
                if (charCount > 0)
                {
                    std::reverse(left, right);
                    std::advance(left, charCount);
                    charCount = 0;
                }
                ++spaceCount;
            }
            else
            {
                if (charCount == 0 && spaceCount > 0)
                    std::advance(left, 1);

                ++charCount;
            }

            if (right == s.end())
                break;
            
            std::advance(right, 1);
        }

        if (left != s.end())
            s.erase(left, s.end());

        return s;
    }
};

int main()
{
    Solution s;
    
    std::string input{ "  hello  world  " };
    //std::string input{ "the sky is blue" };
    std::cout << s.reverseWords(input) << std::endl;

    return 0;
}

// class Solution {
// public:
//     std::vector<int> maxSlidingWindow(std::vector<int>& nums, int k) {
//         int max = -100000;
//         auto left = nums.begin();
//         auto right = std::next(left, k);
//         using dpair = std::pair<int, int>;
//         std::deque<dpair> d;

//         int index = 0;
//         while (left < right)
//         {
//             int const value = *left;
//             if (d.empty())
//                 d.push_back(std::make_pair(value, index));
//             else
//             {
//                 while (!d.empty() && d.back().first <= value)
//                     d.pop_back();
//                 d.push_back(std::make_pair(value, index));
//             }

//             ++index;
//             std::advance(left, 1);
//         }

//         std::vector<int> result = std::vector<int>{ d.front().first };
//         result.reserve(nums.size() - k + 1);

//         while (right != nums.end())
//         {
//             if (d.front().second <= index - k)
//                 d.pop_front();

//             int const value = *right;
//             while (!d.empty() && d.back().first < value)
//                 d.pop_back();
//             d.push_back(std::make_pair(value, index));

//             ++right;
//             ++index;
//             result.push_back(d.front().first);
//         }
//         return result;
//     }
// };