#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <regex>
#include <array>

// leetcode 689. Maximum Sum of 3 Non-Overlapping Subarrays

class Solution {
public:
    std::vector<int> maxSumOfThreeSubarrays(std::vector<int>& nums, int k)
    {
        int step = k - 1;
        int prefixCount = nums.size() - step;

        int sum = 0;
        for (int i = 0; i < step; ++i)
            sum += nums[i];

        std::vector<int> kPrefix(prefixCount, 0);

        for (int i = step; i < nums.size(); ++i)
        {
            sum += nums[i];

            int kPrefixIndex = i - step;
            kPrefix[kPrefixIndex] = sum;

            sum -= nums[kPrefixIndex];
        }

        int max = -1;
        int maxPrefixIndex = -1;
        std::vector<int> maxPrefix(prefixCount);
        for (int i = k; i < prefixCount; ++i)
        {
            if (kPrefix[i - k] > max)
            {
                max = kPrefix[i - k];
                maxPrefixIndex = i - k;
            }

            maxPrefix[i] = maxPrefixIndex;
        }

        struct IntResult
        {
            int left;
            int right;
            int value;
        };

        IntResult maxValue{ 0, 0, 0 };
        std::vector<IntResult> dp2(prefixCount);
        for (int i = k; i < prefixCount; ++i)
        {
            int left = maxPrefix[i];
            int right = i;

            int value = kPrefix[left] + kPrefix[right];
            if (value > maxValue.value)
            {
                maxValue.left = left;
                maxValue.right = right;
                maxValue.value = value;
            }

            dp2[i] = maxValue;
        }

        maxValue = { 0, 0, 0 };
        for (int i = k * 2; i < prefixCount; ++i)
        {
            int left = i - k;
            int right = i;
            auto& leftInfo = dp2[left];
            int value = leftInfo.value + kPrefix[right];
            if (value > maxValue.value)
            {
                maxValue.value = value;
                maxValue.left = left;
                maxValue.right = right;
            }
        }

        int index1 = dp2[maxValue.left].left;
        int index2 = dp2[maxValue.left].right;
        int index3 = maxValue.right;

        return std::vector<int>{ index1, index2, index3 };
    }
};

std::ostream& operator<<(std::ostream& os, const std::vector<int>& values)
{
    os << "[";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i != 0) {
            os << ", ";
        }
        os << values[i];
    }
    return os << "]";
}

int main(int argc, char* argv[])
{
    std::cout << Solution{}.maxSumOfThreeSubarrays(std::vector<int>{ 1,2,1,2,6,7,5,1 }, 2) << std::endl;
    std::cout << Solution{}.maxSumOfThreeSubarrays(std::vector<int>{ 1,2,1,2,1,2,1,2,1 }, 2) << std::endl;
    std::cout << Solution{}.maxSumOfThreeSubarrays(std::vector<int>{ 1, 2, 1, 2, 6, 7, 5, 1, 5, 2, 1, 9 }, 3) << std::endl;

    return 0;
}
