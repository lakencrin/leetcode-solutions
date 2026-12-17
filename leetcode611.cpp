#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>

// leetcode 611. Valid Triangle Number
class Solution
{
public:
    int triangleNumber(std::vector<int>& nums)
    {
        std::sort(nums.begin(), nums.end());
        int numCount = static_cast<int>(nums.size());
        int count = 0;
        for (int i = numCount - 1; i > 1; --i)
        {
            auto left = nums.begin();
            auto right = std::next(nums.begin(), i - 1);
            while (left != right)
            {
                if ((*left + *right) > nums[i])
                {
                    count += std::distance(left, right);
                    --right;
                }
                else
                    ++left;
            }
        }
        return count;
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.triangleNumber(std::vector<int>{2,2,3,4}) << std::endl;
    std::cout << s.triangleNumber(std::vector<int>{4, 2, 3, 4}) << std::endl;
	return 0;
}
