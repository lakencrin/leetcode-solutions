#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>

// leetcode 458. Poor Pigs
class Solution {
public:
    int poorPigs(int buckets, int minutesToDie, int minutesToTest)
    {
        int sessionCount = minutesToTest / minutesToDie;
        int pigStateCount = sessionCount + 1;
        int pigCount = 0;

        int cur = 1;
        while (cur < buckets)
            {
                ++pigCount;
                cur *= pigStateCount;
            }
        return pigCount;
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.poorPigs(4, 15, 15) << std::endl;
    std::cout << s.poorPigs(4, 15, 30) << std::endl;
    std::cout << s.poorPigs(23, 15, 45) << std::endl;
	return 0;
}
