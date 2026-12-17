#include <vector>
#include <string>
#include <iostream>

//class Solution {
//public:
//    int jump(std::vector<int>& nums) {
//        std::vector<int> dp(nums.size(), 0xfffffff);
//        dp[0] = 0;
//
//        for (int i = 0; i < nums.size(); ++i)
//        {
//            int const curValue = nums[i];
//            for (int j = i + 1; j <= (i + curValue) && j < nums.size(); ++j)
//                dp[j] = std::min(dp[j], dp[i] + 1);
//
//            if (i + curValue >= nums.size() - 1)
//                break;
//        }
//
//        return dp[nums.size() - 1];
//    }
//};

class Solution {
public:
    int jump(std::vector<int>& nums) {
        int index = 0;
        int count = 0;

        int minIndex = 0;
        int maxIndex = 1;

        while (true)
        {
            ++count;
            int max = 0;
            for (int i = minIndex; i < maxIndex; ++i)
            {
                max = std::max(max, i + nums[i]);
            }
            minIndex = maxIndex;
            maxIndex = max + 1;

            if (maxIndex > nums.size() - 1)
                break;
        }
        return count;
    }
};


int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.jump(std::vector<int>{ 2, 3, 1, 1, 4 }) << std::endl;
    std::cout << s.jump(std::vector<int>{ 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 1, 0 }) << std::endl;
	return 0;
}

