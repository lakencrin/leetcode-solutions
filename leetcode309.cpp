#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>

class Solution {
public:
    int maxProfit(std::vector<int>& prices) {
        int const size = prices.size();
        std::vector<int> buying(size, 0);
        std::vector<int> selling(size, 0);

        for (int i = size - 1; i >= 0; --i)
        {
            {
                int curValue = 0;
                if (i + 1 != size)
                    curValue = std::max(buying[i + 1], selling[i + 1] - prices[i]);
                buying[i] = curValue;
            }
            {
                int prev2 = 0;
                int prev1 = 0;
                if (i + 1 < size)
                {
                    prev1 = selling[i + 1];
                    if (i + 2 != size)
                        prev2 = buying[i + 2];
                }
                prev2 += prices[i];
                selling[i] = std::max(prev1, prev2);
            }
        }

        return buying[0];
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.maxProfit(std::vector <int>{ 1,2,3,0,2 }) << std::endl;
    std::cout << s.maxProfit(std::vector <int>{ 1 }) << std::endl;

	return 0;
}