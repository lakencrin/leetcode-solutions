#include <vector>
#include <string>
#include <string_view>
#include <algorithm>
#include <iostream>
static int dp[1001][1001] = {};
const int flagValue = 0xffffffff;

class Solution {
public:
    //int numDistinct(std::string s, std::string t)
    //{
    //    static int dp[1001][1001] = {};
    //    std::memset(dp, 0, sizeof(dp));

    //    int const ssize = s.size();
    //    int const tsize = t.size();

    //    for (int si = 0; si < ssize; ++si)
    //        dp[0][si] = 1;

    //    for (int ti = 1; ti <= tsize; ++ti)
    //    {
    //        for (int si = 1; si <= ssize; ++si)
    //        {
    //            if (s[si - 1] == t[ti - 1])
    //                dp[ti][si] = std::max(dp[ti - 1][si - 1], dp[ti][si - 1] + 1);
    //            else
    //                dp[ti][si] = dp[ti - 1][si - 1];

    //        }
    //    }
    //}

    int numDistinct(std::string s, std::string t)
    {
        int const ssize = s.size();
        int const tsize = t.size();

        std::vector<int> prevRow(s.size() + 1, 1);
        //prevRow[ssize] = 1;
        std::vector<int> row(s.size() + 1, 0);

        for (int ti = tsize - 1; ti >= 0; --ti)
        {
            for (int si = ssize - 1; si >= 0; --si)
            {
                if (s[si] == t[ti])
                    row[si] = prevRow[si + 1] + row[si + 1];
                else
                    row[si] = row[si + 1];
            }
            prevRow.swap(row);
            row[ssize] = 0;
        }

        //std::memset(dp, 0xff, sizeof(dp));
        return prevRow[0];
    }
};

int main()
{
    Solution s;

    std::cout << s.numDistinct("rabbbit", "rabbit") << std::endl;
    std::cout << s.numDistinct("babgbag", "bag") << std::endl;
    return 0;
}
