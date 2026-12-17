#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>


class Solution {
public:
    int maxEnvelopes(std::vector<std::vector<int>>& envelopes)
    {
        std::sort(envelopes.begin(), envelopes.end(), [](const std::vector<int>& left, const std::vector<int>& right)
            {
                return (left[0] < right[0]) || (left[0] == right[0] && left[1] > right[1]);
            });

        int const size = envelopes.size();
        std::vector<std::pair<int, int>> buckets;
        buckets.emplace_back(envelopes[0][0], envelopes[0][1]);

        for (int i = 1; i < size; ++i)
        {
            std::pair<int, int>& lastEnv = buckets.back();
            std::pair<int, int> currEnv = std::make_pair(envelopes[i][0], envelopes[i][1]);

            if (currEnv.second > lastEnv.second)
            {
                buckets.emplace_back(currEnv);
            }
            else
            {
                auto iter = std::lower_bound(buckets.begin(), buckets.end(), currEnv, [](const std::pair<int, int>& left, const std::pair<int, int>& right)
                    {
                        return left.second < right.second;
                    });
                iter->swap(currEnv);
            }
        }
        return buckets.size();
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::vector<std::vector<int>> matrix
    {
        //{ 5, 4 }, { 6, 4 }, { 6, 7 }, { 2, 3 },

        //{ 46, 89 },
        //{ 50, 53 },
        //{ 50, 64 },
        //{ 52, 68 },
        //{ 72, 45 },
        //{ 77, 81 },

        //{ 1, 1 },
        //{ 1, 1 },
        //{ 1, 1 },

        {{2,100},{3,200},{4,300},{5,500},{5,400},{5,250},{6,370},{6,360},{7,380}}
        //{{4,5},{4,6},{6,7},{2,3},{1,1}}
    };
    std::cout << s.maxEnvelopes(matrix);
	return 0;
}