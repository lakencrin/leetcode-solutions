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

// leetcode 600. Non-negative Integers without Consecutive Ones

class Solution {
public:

    int findIntegers(int n)
    {
        if (n < 2)
            return n + 1;
        //if (n < 3)
        //    return n + 1;
        //if (n == 3)
        //    return 3;

        std::array<int, 32> dp0{ 0, 1 };
        std::array<int, 32> dp1{ 1, 1 };

        for (int i = 2; i < 32; ++i)
        {
            dp0[i] = dp0[i - 1] + dp1[i - 1];
            dp1[i] = dp0[i - 1];
        }

        int digitCount = 1;
        int mask = 0b1;
        while (mask < n)
        {
            mask <<= 1;
            digitCount++;
        }

        //mask >>= 1;
        //digitCount--;

        int count = 0;
        bool prevOne = false;
        bool doubleOne = false;
        while (mask)
        {
            if (n & mask)
            {
                count += (dp0[digitCount - 1] + dp1[digitCount - 1]);
                if (prevOne)
                {
                    doubleOne = true;
                    break;
                }
            }

            prevOne = !!(n & mask);

            digitCount--;
            mask >>= 1;
        }

        return count + static_cast<int>(!doubleOne);
    }
};

int main(int argc, char* argv[])
{

    std::cout << Solution{}.findIntegers(0) << std::endl;
    std::cout << Solution{}.findIntegers(1) << std::endl;
    std::cout << Solution{}.findIntegers(2) << std::endl;
    std::cout << Solution{}.findIntegers(3) << std::endl;
    std::cout << Solution{}.findIntegers(4) << std::endl;
    std::cout << Solution{}.findIntegers(5) << std::endl;
    std::cout << Solution{}.findIntegers(6) << std::endl;
    std::cout << Solution{}.findIntegers(7) << std::endl;
    std::cout << Solution{}.findIntegers(8) << std::endl;

     std::cout << Solution{}.findIntegers(42) << std::endl;
     std::cout << Solution{}.findIntegers(46) << std::endl;
     std::cout << Solution{}.findIntegers(146) << std::endl;
     std::cout << Solution{}.findIntegers(444446) << std::endl;
     std::cout << Solution{}.findIntegers(1'000'000'000) << std::endl;


    return 0;
}
