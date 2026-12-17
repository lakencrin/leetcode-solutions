#include <vector>
#include <algorithm>
#include <iostream>

class Solution {
public:
    int removeDuplicates(std::vector<int>& nums) {
        int result = 0;

        auto slow = nums.begin();
        auto fast = slow;

        int currentValue = *slow;
        int currentCount = 0;

        while (fast != nums.end())
        {
            int const value = *slow;
            int currentValueCount = 1;
            while (fast != std::prev(nums.end()) && *fast == *std::next(fast))
            {
                ++currentValueCount;
                std::advance(fast, 1);
            }

            if (currentValueCount > 2)
            {
                currentValueCount = 2;
            }
            /*else
            {
                std::advance(slow, currentValueCount);
                std::advance(fast, 1);
            }*/

            while (currentValueCount)
            {
                *slow = *fast;
                std::advance(slow, 1);

                --currentValueCount;
            }
            std::advance(fast, 1);
        }

        return std::distance(nums.begin(), slow);
    }
};

int main()
{
    Solution s;
    //std::vector<int> input{ 0,0,0,1,1,1,1,2,2,3 }; // 7
    std::vector<int> input{ 1,1,1,2,2,3 }; // 5
    int result = s.removeDuplicates(input);
    
    std::cout << result << std::endl;
    for (int& i : input)
    {
        std::cout << i << ' ';
    }
    std::cout << std::endl;

    return 0;
}

//class Solution {
//public:
//    int removeDuplicates(std::vector<int>& nums) {
//        int currentValue = -1000000;
//        int currentCount = 0;
//
//        int result = 0;
//        auto slow = nums.begin();
//        auto fast = slow;
//
//        while (fast != nums.end())
//        {
//            int const value = *slow;
//            if (value > currentValue)
//            {
//                currentValue = value;
//                currentCount = 1;
//                ++result;
//                std::advance(slow, 1);
//                std::advance(fast, 1);
//            }
//            else if (value < currentValue)
//            {
//                while (fast != nums.end() && *fast < currentValue)
//                    std::advance(fast, 1);
//                if (fast == nums.end())
//                    break;
//                else
//                    std::iter_swap(slow, fast);
//            }
//            else
//            {
//                ++currentCount;
//                if (currentCount > 2)
//                {
//                    while (fast != nums.end() && *fast <= value)
//                        std::advance(fast, 1);
//
//                    if (fast == nums.end())
//                        break;
//                    else
//                    {
//                        std::iter_swap(slow, fast);
//                    }
//                }
//                else
//                {
//                    ++result;
//                    std::advance(slow, 1);
//                    std::advance(fast, 1);
//                }
//            }
//        }
//
//        return result;
//    }
//};