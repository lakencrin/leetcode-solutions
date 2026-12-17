#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>

class Sol
{
    std::vector<int>& stones;
    size_t const size;
    std::vector<std::vector<uint8_t>> dp;

public:
    Sol(std::vector<int>& stones)
        : stones{ stones }
        , size{ stones.size() }
        , dp(size, std::vector<uint8_t>(size, 0xff))
    {
    }

    bool calc()
    {
        return recurse(0, 0);
    }

    bool recurse(int stoneIndex, int lastJump)
    {
        if (stoneIndex == size - 1)
            return true;

        if (uint8_t dpValue = dp[stoneIndex][lastJump]; dpValue != 0xff)
            return !!dpValue;

        int stonePos = stones[stoneIndex];
        int left = stonePos + lastJump - 1;
        int middle = stonePos + lastJump;
        int right = stonePos + lastJump + 1;

        bool success = false;
        for (int i = stoneIndex + 1; i < size; ++i)
        {
            int curStone = stones[i];
            if (curStone > right)
                break;

            if (left > stonePos && curStone == left)
                if (recurse(i, lastJump - 1))
                {
                    success = true;
                    break;
                }

            if (middle > stonePos && curStone == middle)
                if (recurse(i, lastJump))
                {
                    success = true;
                    break;
                }

            if (curStone == right && recurse(i, lastJump + 1))
            {
                success = true;
                break;
            }
        }

        dp[stoneIndex][lastJump] = success;
        return success;
    }
};

class Solution {
public:
    bool canCross(std::vector<int>& stones) {
        if (stones[1] != 1)
            return false;

        Sol s{ stones };
        return s.calc();
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << std::boolalpha << s.canCross(std::vector<int>{ 0,1,3,5,6,8,12,17 }) << std::endl;
    std::cout << std::boolalpha << s.canCross(std::vector<int>{ 0, 1, 2, 3, 4, 8, 9, 11 }) << std::endl;
	return 0;
}