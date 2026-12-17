#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>

class Sol
{
    std::vector<std::vector<int>>& matrix;
    int const m = matrix.size();
    int const n = matrix.front().size();
    std::vector<std::vector<uint16_t>> dp;

public:
    Sol(std::vector<std::vector<int>>& matrix)
        : matrix{ matrix }
    {

    }

    int calc()
    {
        int const m = matrix.size();
        int const n = matrix.front().size();

        dp.clear();
        dp.resize(m, std::vector<uint16_t>(n, 0xffff));

        int max = 0;
        for (int row = 0; row < m; ++row)
            for (int col = 0; col < n; ++col)
                max = std::max(max, recurse(row, col));

        return max;
    }

    int recurse(int row, int col)
    {
        if (uint16_t val = dp[row][col]; val != 0xffff)
            return val;

        int cur = matrix[row][col];

        int val = 1;
        if (row + 1 != m && matrix[row + 1][col] > cur)
        {
            val = std::max(val, recurse(row + 1, col) + 1);
        }
        if (row > 0 && matrix[row - 1][col] > cur)
        {
            val = std::max(val, recurse(row - 1, col) + 1);
        }
        if (col > 0 && matrix[row][col - 1] > cur)
        {
            val = std::max(val, recurse(row, col - 1) + 1);
        }
        if (col + 1 != n && matrix[row][col + 1] > cur)
        {
            val = std::max(val, recurse(row, col + 1) + 1);
        }
        dp[row][col] = val;
        return val;
    }
};

class Solution {
public:
    int longestIncreasingPath(std::vector<std::vector<int>>& matrix) {
        Sol s{ matrix };
        return s.calc();
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::vector<std::vector<int>> matrix
    {
        //{9,9,4}, {6,6,8}, {2,1,1}
        //{ 3, 4, 5 },
        //{ 3, 2, 6 },
        //{ 2, 2, 1 }, 
        //{1}
    };
    std::cout << s.longestIncreasingPath(matrix);
	return 0;
}