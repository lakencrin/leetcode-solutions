#include <vector>
#include <string>
#include <iostream>

class Solution {
public:
    int numDecodings(std::string s) {
        int const size = s.size();

        std::vector<int> dp(size + 1, 0);
        //int dp[size + 1];
        //std::memset(dp, 0, size * sizeof(int));

        dp[size] = 1;
        dp[size - 1] = s[size - 1] == '0' ? 0 : 1;

        for (int i = size - 2; i >= 0; --i)
        {
            char const c = s[i];
            char const pc = s[i + 1];
            if (c == '0')
                dp[i] = 0;
            else if (c == '1' || (c == '2' && (pc >= '0' && pc <= '6')))
                dp[i] = dp[i + 1] + dp[i + 2];
            else
                dp[i] = dp[i + 1];
        }
        return dp[0];
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.numDecodings("112") << std::endl;
    std::cout << s.numDecodings("226") << std::endl;
    std::cout << s.numDecodings("12") << std::endl;
    std::cout << s.numDecodings("11106") << std::endl;
	return 0;
}