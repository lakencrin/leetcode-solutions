#include <vector>
#include <iostream>
#include <queue>
#include <utility>
#include <algorithm>

std::ostream& operator<<(std::ostream& out, const std::vector<int>& v);

// leetcode 410. Split Array Sum
class Sol
{
    const std::vector<int>& nums;
    std::vector<int> prefix;
    int const k;

public:
    Sol(const std::vector<int>& nums, int k)
        : nums{ nums }
        , k{ k }
    {
        prefix.resize(nums.size(), 0);
        prefix[0] = nums[0];
        for (int i = 1; i < nums.size(); ++i)
            prefix[i] = prefix[i - 1] + nums[i];
    }

    int calc()
    {
        int const maxSum = prefix.back();
        int const minSum = maxSum / k;
        if (maxSum == minSum)
            return maxSum;

        int left = minSum;
        int right = maxSum;
        while (true)
        {
            int cur = (right + left) / 2;
            if (check(cur))
                right = cur;
            else
                left = cur;

            if (right - left < 2)
                return left + 1;
        }
    }

    bool check(int maxSum)
    {
        int groupCount = k;
        auto startIter = prefix.begin();
        int startIndex = 0;

        int curSum = 0;
        while (groupCount)
        {
            if (startIter == prefix.end())
                return false;
            
            int startIndex = std::distance(prefix.begin(), startIter);
            int endIndex = (prefix.size() - startIndex - groupCount + 1);
            auto endIter = std::next(startIter, endIndex);

            int maxIndex = nums.size() + 1 - startIndex - groupCount;
            auto iter = std::upper_bound(startIter, endIter, curSum + maxSum);
            if (iter == startIter)
                return false;

            std::advance(iter, -1);
            int groupSum = *iter - curSum;

            startIter = std::next(iter);
            curSum += groupSum;
            --groupCount;
        }
        
        return startIter == prefix.end();
    }
};

class Solution
{
public:
    int splitArray(std::vector<int>& nums, int k)
    {
        Sol s{ nums, k };
        return s.calc();
    }
};


int main()
{
    Solution s;
    // std::cout << s.splitArray(std::vector<int>{ 7, 2, 5, 10, 8 }, 2) << std::endl;
    // std::cout << s.splitArray(std::vector<int>{ 1, 2, 3, 4, 5 }, 2) << std::endl;
    // std::cout << s.splitArray(std::vector<int>{ 7, 2, 5, 10, 8 }, 4) << std::endl;
    // std::cout << s.splitArray(std::vector<int>{ 1, 4, 4 }, 3) << std::endl;

    std::cout << s.splitArray(std::vector<int>{ 1, 2, 3, 4, 5 }, 1) << std::endl;


    return 0;
}

std::ostream& operator<<(std::ostream& out, const std::vector<int>& v)
{
    for (int i : v)
        out << i << ' ';
    return out;
}