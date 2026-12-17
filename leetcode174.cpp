#include <vector>
#include <string>
#include <iostream>
#include <queue>

class Sol
{
    std::vector<std::vector<int>>& dungeon;
    int const rowCount;
    int const colCount;
    std::vector<std::vector<int>> dp;

public:
    Sol(std::vector<std::vector<int>>& dungeon)
        : dungeon{ dungeon }
        , rowCount{ static_cast<int>(dungeon.size()) }
        , colCount{ static_cast<int>(dungeon.front().size()) }
        , dp(rowCount, std::vector<int>(colCount, 0))
    {
    }

    int calc()
    {
        int curHealth = dungeon[rowCount - 1][colCount - 1];
        dp[rowCount - 1][colCount - 1] = curHealth > 0 ? 0 : curHealth;

        for (int col = colCount - 2; col >= 0; --col)
        {
            int right = dp[rowCount - 1][col + 1];
            int cur = right + dungeon[rowCount - 1][col];
            dp[rowCount - 1][col] = cur > 0 ? 0 : cur;
        }
        for (int row = rowCount - 2; row >= 0; --row)
        {
            int down = dp[row + 1][colCount - 1];
            int cur = down + dungeon[row][colCount - 1];
            dp[row][colCount - 1] = cur > 0 ? 0 : cur;
        }

        for (int row = rowCount - 2; row >= 0; --row)
        {
            for (int col = colCount - 2; col >= 0; --col)
            {
                int right = dp[row][col + 1];
                int down = dp[row + 1][col];
                int cur = std::max(down, right) + dungeon[row][col];
                dp[row][col] = cur > 0 ? 0 : cur;
            }
        }
        return dp[0][0];
    }
};

class Solution {
public:

    int calculateMinimumHP(std::vector<std::vector<int>>& dungeon) {

        Sol s{ dungeon };
        int minimumHp = s.calc();
        return minimumHp > 0 ? 1 : std::abs(minimumHp - 1);
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::vector<std::vector<int>> dungeon
    {
        { 1, -3, 3 },
        { 0, -2, 0 },
        { -3, -3, -3 },
    };
    // std::vector<std::vector<int>> dungeon
    // {
    //     { 0, -3 },
    // };
    //std::vector<std::vector<int>> dungeon
    //{
    //    { 2 }, { 1 },
    //};
    std::cout << s.calculateMinimumHP(dungeon) << std::endl;

	return 0;
}