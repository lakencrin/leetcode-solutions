#include <vector>
#include <string>
#include <iostream>
#include <unordered_set>
#include <unordered_map>

// leetcode 741. Cherry Pickup
class Solution {
    static int makeIndex(int i1, int i2, int j1, int size)
    {
        return size * size * i1 + size * i2 + j1;
    }
    
    static int constexpr MAX_SIZE = 50;
    static int constexpr MAX_DP_SIZE = MAX_SIZE * MAX_SIZE * MAX_SIZE * 2;
    int dp[MAX_DP_SIZE]{};
public:
    int cherryPickup(std::vector<std::vector<int>>& grid)
    {
        int const size = grid.size();
        int const dpSize = size * size * size;

        auto getIndex = [size](int i1, int j1, int i2) -> int
            {
                return i1 * size * size + j1 * size + i2;
            };


        std::vector<int> dp(dpSize);
        dp[getIndex(0, 0, 0)] = grid[0][0];

        for (int t = 1; t < 2 * size - 1; ++t)
        {
            int mini = std::max(t - size + 1, 0);
            int maxi = std::min(t, size - 1);
            for (int i1 = mini; i1 <= maxi; ++i1)
            {
                int j1 = t - i1;
                for (int i2 = mini; i2 <= maxi; ++i2)
                {
                    int j2 = t - i2;

                    int newValue = -1;
                    int v1 = grid[i1][j1];
                    int v2 = grid[i2][j2];
                    if (v1 != -1 && v2 != -1)
                    {
                        if (i1 && i2)
                            newValue = std::max(newValue, dp[getIndex(i1 - 1, j1, i2 - 1)]);
                        if (i1 && j2)
                            newValue = std::max(newValue, dp[getIndex(i1 - 1, j1, i2)]);
                        if (j1 && i2)
                            newValue = std::max(newValue, dp[getIndex(i1, j1 - 1, i2 - 1)]);
                        if (j1 && j2)
                            newValue = std::max(newValue, dp[getIndex(i1, j1 - 1, i2)]);

                        if (newValue != -1)
                        {
                            if (i1 == i2)
                                newValue += v1;
                            else
                                newValue += v1 + v2;
                        }
                    }
                    else
                    {
                        newValue = -1;
                    }
                    
                    dp[getIndex(i1, j1, i2)] = newValue;
                }
            }
        }

        int result = dp[getIndex(size - 1, size - 1, size - 1)];
        return result == -1 ? 0 : result;
    }
};

int main(int argc, char* argv[])
{
    //std::cout << Solution{}.cherryPickup(
    //    std::vector<std::vector<int>>
    //    {
    //        std::vector<int>{ 0, 1, -1 },
    //        std::vector<int>{ 1, 0, -1 },
    //        std::vector<int>{ 1, 1, 1 },
    //    }
    //) << std::endl;
    //
    //std::cout << Solution{}.cherryPickup(
    //    std::vector<std::vector<int>>
    //    {
    //        std::vector<int>{ 1, 1, -1 },
    //        std::vector<int>{ 1, -1, 1 },
    //        std::vector<int>{ -1, 1, 1 },
    //    }
    //) << std::endl;

    //std::cout << Solution{}.cherryPickup(
    //    std::vector<std::vector<int>>
    //    {
    //        std::vector<int>{ 1 },
    //    }
    //) << std::endl;

    //std::cout << Solution{}.cherryPickup(
    //    std::vector<std::vector<int>>
    //{
    //    std::vector<int>{ 1, -1 },
    //    std::vector<int>{ -1, 1 },
    //}
    //) << std::endl;

    std::cout << Solution{}.cherryPickup(
        std::vector<std::vector<int>>
    {
        std::vector<int>{1, -1, 1, -1, 1, 1, 1, 1, 1, -1},
        std::vector<int>{-1, 1, 1, -1, -1, 1, 1, 1, 1, 1},
        std::vector<int>{1, 1, 1, -1, 1, 1, 1, 1, 1, 1},
        std::vector<int>{1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, 
        std::vector<int>{-1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, 
        std::vector<int>{1, -1, 1, 1, 1, 1, -1, 1, 1, 1}, 
        std::vector<int>{1, 1, 1, -1, 1, 1, -1, 1, 1, 1}, 
        std::vector<int>{1, -1, 1, -1, -1, 1, 1, 1, 1, 1}, 
        std::vector<int>{1, 1, -1, -1, 1, 1, 1, -1, 1, -1},
        std::vector<int>{1, 1, -1, 1, 1, 1, 1, 1, 1, 1}
    }
    ) << std::endl;

    return 0;
}
