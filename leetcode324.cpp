#include <vector>
#include <iostream>
#include <queue>

std::ostream& operator<<(std::ostream& out, const std::vector<int>& v);

// leetcode 324. Wiggle sort II
class MedianFinder
{

public:
    static int calc(const std::vector<int>& nums, int k)
    {
        return recurse(nums, k);
    }

    static int recurse(const std::vector<int> nums, int k)
    {
        int midIndex = (nums.size()) / 2;
        int pivot = (nums[0] + nums.back() + nums[midIndex]) / 3;

        std::vector<int> less;
        std::vector<int> greater;
        int equalCount = 0;

        for (int x : nums)
        {
            if (x > pivot)
                greater.push_back(x);
            else if (x < pivot)
                less.push_back(x);
            else
                ++equalCount;
        }

        if (k < less.size())
            return recurse(less, k);

        if (k < equalCount + less.size())
            return pivot;

        int greaterKIndex = k - equalCount - less.size();
        return recurse(greater, greaterKIndex);
    }
};

class Solution {
public:
    void split
    (
        const std::vector<int>& nums,
        std::vector<int>& less,
        std::vector<int>& equal,
        std::vector<int>& greater
    )
    {
        int const median = this->median(nums);
        for (int x : nums)
        {
            if (x > median)
                greater.push_back(x);
            else if (x < median)
                less.push_back(x);
            else
                equal.push_back(x);
        }
    }

    int median(const std::vector<int>& nums)
    {
        int medianIndex = (nums.size() - 1) / 2;
        return MedianFinder::recurse(nums, medianIndex);
    }

    void wiggleSort(std::vector<int>& nums)
    {
        int valleyCount = (nums.size() + 1) / 2;
        int peakCount = nums.size() / 2;

        std::vector<int> less;
        std::vector<int> equal;
        std::vector<int> greater;
        split(nums, less, equal, greater);

        bool useEqualValues = (less.size() < valleyCount);
        for (int i = 0; i < valleyCount - less.size(); ++i)
        {
            nums[i * 2] = equal.back();
        }
        for (int i = 0; i < less.size(); ++i)
        {
            nums[(i + valleyCount - less.size()) * 2] = less[i];
        }

        for (int i = 0; i < greater.size(); ++i)
        {
            nums[i * 2 + 1] = greater[i];
        }
        for (int i = greater.size(); i < peakCount; ++i)
        {
            nums[i * 2 + 1] = equal.back();
        }
    }
};

int main()
{
    Solution s;
    std::vector<int> input;
    
    input = { 1, 5, 1, 1, 6, 4 };
    s.wiggleSort(input);
    std::cout << input << std::endl;

    input = { 1,3,2,2,3,1 };
    s.wiggleSort(input);
    std::cout << input << std::endl;

    input = { 4, 5, 5, 6 };
    s.wiggleSort(input);
    std::cout << input << std::endl;

    return 0;
}

std::ostream& operator<<(std::ostream& out, const std::vector<int>& v)
{
    for (int i : v)
        out << i << ' ';
    return out;
}