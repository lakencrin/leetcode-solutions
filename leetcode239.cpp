#include <vector>
#include <algorithm>
#include <iostream>
#include <set>
#include <map>
#include <deque>
#include <queue>

class Solution {
public:
    std::vector<int> maxSlidingWindow(std::vector<int>& nums, int k) {

        auto left = nums.begin();
        auto right = left;
        auto const end = nums.end();

        std::deque<int> positionDeque;
        std::vector<int> result;
        result.reserve(nums.size() - k + 1);

        int leftIndex = 0;
        int index = 0;
        while (right != end)
        {
            while (!positionDeque.empty() && nums[positionDeque.back()] < *right)
                positionDeque.pop_back();
            positionDeque.push_back(index);

            if (positionDeque.front() < leftIndex)
                positionDeque.pop_front();

            if (index + 1 >= k)
            {
                ++left;
                ++leftIndex;

                result.push_back(nums[positionDeque.front()]);
            }
            ++right;
            ++index;
        }

        return result;
    }
};


int main()
{
    Solution s;
    std::vector<int> input{ 1,3,-1,-3,5,3,6,7 };
    //std::vector<int> input{ 7, 2, 4 };
    int const k = 3;

    std::vector<int> result = s.maxSlidingWindow(input, k);
    for (int r : result)
        std::cout << r << ' ';
    std::cout << std::endl;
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