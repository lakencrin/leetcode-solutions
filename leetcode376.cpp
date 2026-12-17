#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>

// leetcode 376. Wiggle Subsequence

class Solution
{
public:
    int wiggleMaxLength(std::vector<int>& nums)
    {
        if (nums.size() == 1)
            return 1;

        int peak = nums[0];
        int valley = nums[0];

        int i = 0;
        int count = 1;

        bool increasing = false;

        while (i + 1 < nums.size())
        {
            int& index = i;
            // if (index + 1 == nums.size())
            //     break;

            if (nums[index] == nums[index + 1])
            {
                ++i;
                continue;
            }

            //increasing = nums[index] < nums[index + 1];

            if ((index + 1) < nums.size() && nums[index] < nums[index + 1])
            {
                while (nums[index] <= nums[index + 1])
                {
                    ++index;
                    if (index + 1 >= nums.size())
                        break;
                }
                peak = nums[index];
                ++count;
            }
            if (index + 1 < nums.size() && nums[index] > nums[index + 1])
            {
                while (nums[index] >= nums[index + 1])
                {
                    ++index;
                    if (index + 1 >= nums.size())
                        break;
                }
                valley = nums[index];
                ++count;
            }

        }

        return count;
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.wiggleMaxLength(std::vector<int>{ 1, 7, 4, 9, 2, 5 }) << std::endl;
    std::cout << s.wiggleMaxLength(std::vector<int>{ 1, 17, 5, 10, 13, 15, 10, 5, 16, 8 }) << std::endl;
    std::cout << s.wiggleMaxLength(std::vector<int>{ 1, 2, 3, 4, 5, 6, 7, 8, 9 }) << std::endl;
    std::cout << s.wiggleMaxLength(std::vector<int>{ 1, 3, 3, 5, 2 }) << std::endl;

	return 0;
}