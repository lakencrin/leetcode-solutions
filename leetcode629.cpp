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

// leetcode 629. K Inverse Pairs Array

class Solution {
    static constexpr int MOD_VALUE = 1'000'000'007ull;
    static int mod(int value)
    {
        return value % MOD_VALUE;
    }

public:
    int kInversePairs(int n, int k) {
        if (n == 1)
            return k == 0 ? 1 : 0;

        std::vector<int> curr{ 1, 1 };
        std::vector<int> prev;
        std::vector<int> prefix{ 0, 1, 2 };
        std::vector<int> prevPrefix;

        for (int i = 3; i <= n; ++i)
        {
            prev.swap(curr);
            prevPrefix.swap(prefix);

            int currMax = i * (i - 1) / 2;
            int prevMax = (i - 2) * (i - 1) / 2;
            curr.resize(currMax + 1, 0);
            prefix.resize(currMax + 2, 0);

            int currSum = 0;
            for (int j = 0; j <= currMax; ++j)
            {
                int left = std::max(j - i + 1, 0);
                int right = std::min(prevMax, j);
                
                int value = mod(mod(prevPrefix[right + 1]) + MOD_VALUE - mod(prevPrefix[left]));
                // for (int m = left; m <= right; ++m)
                //     value += prev[m];

                curr[j] = value;
                currSum = mod(currSum + value);
                prefix[j + 1] = currSum;
            }

        }

        if (k >= curr.size())
            return 0;

        return curr[k];
    }
};

int main(int argc, char* argv[])
{
    std::cout << Solution{}.kInversePairs(43, 25) << std::endl;
    std::cout << Solution{}.kInversePairs(300, 999) << std::endl;

    return 0;
}
