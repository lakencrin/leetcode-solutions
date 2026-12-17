#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
class Solution {
public:
    int countDigitOne(int n) {
        int div = 1;
        int pow = 0;
        while (div < n)
        {
            div *= 10;
            ++pow;
        }

        int count = 0;

        while (pow > 0)
        {
            int cur = n / div;
            
            if (cur)
            {
                int curCount = cur == 1
                    ? countDigitOne(div - 1) + n % div + 1
                    : div + div / 10 * cur * pow;

                count += curCount;

                std::cout << cur << ' ' << pow << std::endl;
            }
            --pow;

            n %= div;
            div /= 10;
        }
        
         if (n)
             ++count;

        return count;
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.countDigitOne(10) << std::endl;
    std::cout << s.countDigitOne(1'000'000'000) << std::endl;
    std::cout << s.countDigitOne(56545) << std::endl;
    std::cout << s.countDigitOne(13) << std::endl;
    std::cout << s.countDigitOne(153) << std::endl;
	return 0;
}