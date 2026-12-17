#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

// leetcode 546. Remove Boxes

class Solution {
public:
    std::vector<int> dp;
    static const int arraySize = 101 * 101 * 101;
    
    int n = 0;
    std::vector<int> boxes;

    int removeBoxes(std::vector<int>& boxes)
    {
        n = boxes.size();
        this->boxes.swap(boxes);
        int vecN = (n + 1);
        dp.resize(vecN * vecN * vecN, 0);
        return recurse(0, n - 1, 0);
    }

    int recurse(int left, int right, int k)
    {
        if (left == right)
            return (k + 1) * (k + 1);

        if (left > right)
            return 0;
        int index = left * n * n + right * n + k;

        if (int dpVal = dp[index]; dpVal != 0)
            return dpVal;

        int val = recurse(right, right, k) + recurse(left, right - 1, 0);
        for (int i = left; i < right; ++i)
        {
            if (boxes[i] == boxes[right])
                val = std::max(val, recurse(i + 1, right - 1, 0) + recurse(left, i, k + 1));
        }

        dp[index] = val;
        return val; 
    }

};

int main(int argc, char* argv[])
{
    std::cout << Solution{}.removeBoxes(std::vector<int>{ 1, 2, 2, 1 }) << std::endl;
    std::cout << Solution{}.removeBoxes(std::vector<int>{ 1, 3, 2, 2, 2, 3, 4, 3, 1 }) << std::endl;
    std::cout << Solution{}.removeBoxes(std::vector<int>{ 1, 1, 1 }) << std::endl;
    std::cout << Solution{}.removeBoxes(std::vector<int>{ 1 }) << std::endl;
    std::cout << Solution{}.removeBoxes(std::vector<int>{ 1, 2, 2, 1, 1, 1, 2, 1, 1, 2, 1, 2, 1, 1, 2, 2, 1, 1, 2, 2, 1, 1, 1, 2, 2, 2, 2, 1, 2, 1, 1, 2, 2, 1, 2, 1, 2, 2, 2, 2, 2, 1, 2, 1, 2, 2, 1, 1, 1, 2, 2, 1, 2, 1, 2, 2, 1, 2, 1, 1, 1, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 2, 1, 2, 2, 1 }) << std::endl;
    std::cout << Solution{}.removeBoxes(std::vector<int>{ 1, 2, 2, 1, 1, 1, 2, 1, 1, 2, 1, 2, 1, 1, 2, 2 }) << std::endl;
    return 0;
}
