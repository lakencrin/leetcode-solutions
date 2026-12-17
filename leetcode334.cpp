#include <vector>
#include <iostream>
#include <queue>

std::ostream& operator<<(std::ostream& out, const std::vector<int>& v);

// leetcode 334. Increasing Triplet Subsequence
//class Solution
//{
//public:
//    bool increasingTriplet(std::vector<int>& nums)
//    {
//        std::vector<int> stack{ nums[0] };
//        for (int i = 1; i < nums.size(); ++i)
//        {
//            if (nums[i] > stack.back())
//                stack.push_back(nums[i]);
//            else
//            {
//                auto iter = std::lower_bound(stack.begin(), stack.end(), nums[i]);
//                *iter = nums[i];
//            }
//        }
//        return stack.size() >= 3;
//    }
//};

class Solution
{
public:
    bool increasingTriplet(std::vector<int>& nums)
    {
        if (nums.size() < 3)
            return false;

        int max1 = std::numeric_limits<int>::max();
        int max2 = std::numeric_limits<int>::max();
        for (int n : nums)
        {
            if (n > max1)
            {
                if (n > max2)
                {

                    return true;
                }
                else
                {
                    max2 = n;
                }
            }
            else
            {
                max1 = n;
            }
        }
        return false;
    }
};

int main()
{
    Solution s;
    //std::cout << std::boolalpha << s.increasingTriplet(std::vector<int>{ 1, 5, 1, 1, 6, 4 }) << std::endl;
    std::cout << std::boolalpha << s.increasingTriplet(std::vector<int>{ 2, 4, -2, -3 }) << std::endl;
    //std::cout << std::boolalpha << s.increasingTriplet(std::vector<int>{ 2, 1, 5, 0, 4, 6 }) << std::endl;

    return 0;
}

std::ostream& operator<<(std::ostream& out, const std::vector<int>& v)
{
    for (int i : v)
        out << i << ' ';
    return out;
}