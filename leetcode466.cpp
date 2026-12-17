#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>

// leetcode 466. Count The Repetitions
class Solution {
public:
    int getMaxRepetitions(std::string s1, int n1, std::string s2, int n2)
    {
        auto i1 = s1.begin();
        auto i2 = s2.begin();
        int count = 0;

        std::vector<std::pair<int, int>> dp(s2.size(), std::make_pair(-1, 0));
        int c1 = 0;
        while (n1)
        {
            if (*i1 == *i2)
            {
                std::advance(i2, 1);
            }
            std::advance(i1, 1);

            if (i2 == s2.end())
            {
                ++count;
                i2 = s2.begin();
            }

            if (i1 == s1.end())
            {
                ++c1;
                --n1;
                i1 = s1.begin();

                int index2 = std::distance(s2.begin(), i2);
                if (dp[index2].first != -1)
                {
                    int origIndex = dp[index2].first;
                    int origCount = dp[index2].second;
                    int newIndex = c1;
                    int newCount = count;

                    int step = newIndex - origIndex;
                    int stepCount = newCount - origCount;

                    count += (n1 / step) * stepCount;
                    n1 %= step;
                }
                else
                    dp[index2] = std::make_pair(c1, count);

            }
        }
        return count / n2;
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.getMaxRepetitions("acb", 4, "ab", 2) << std::endl;
    std::cout << s.getMaxRepetitions("acb", 1, "acb", 1) << std::endl;
	return 0;
}
