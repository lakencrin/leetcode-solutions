#include <vector>
#include <string>
#include <iostream>
#include <unordered_set>
#include <unordered_map>

// leetcode 730. Count Different Palindromic Subsequences
class Solution {
    static constexpr int MOD_VALUE = 1'000'000'007;
    static int mod(int value)
    {
        while (value < 0)
            value += MOD_VALUE;

        return value % MOD_VALUE;
    }

    //int dp[1001][1001]{};

public:
    int countPalindromicSubsequences(std::string s)
    {
        int const size = s.size();
        std::vector<std::vector<int>> dp(size, std::vector<int>(size, 0));
        int nextSame[4][1001];
        int prevSame[4][1001];

        int last[4]{ -1, -1, -1, -1 };
        for (int i = 0; i < size; ++i)
        {
            int c = s[i] - 'a';
            prevSame[0][i] = last[0];
            prevSame[1][i] = last[1];
            prevSame[2][i] = last[2];
            prevSame[3][i] = last[3];
            last[c] = i;
        }

        int first[4]{ -1, -1, -1, -1 };
        for (int i = size - 1; i >= 0; --i)
        {
            int c = s[i] - 'a';
            nextSame[0][i] = first[0];
            nextSame[1][i] = first[1];
            nextSame[2][i] = first[2];
            nextSame[3][i] = first[3];
            first[c] = i;
        }


        int count = 0;

        for (int i = 0; i < size; ++i)
        {
            for (int j = 0; j < size - i; ++j)
            {
                int l = j;
                int r = j + i;
                if (s[l] != s[r])
                {
                    dp[l][r] = mod(dp[l][r - 1] + dp[j + 1][r] - dp[j + 1][r - 1]);
                }
                else
                {
                    char c = s[l];
                    int value = 0;
                    
                    if (i == 0)
                        value = 1;
                    else if (i == 1)
                        value = 2;
                    else
                    {
                        int low = nextSame[c - 'a'][l];
                        int high = prevSame[c - 'a'][r];
                        value = 2 * dp[l + 1][r - 1];
                    
                        //int* charPos = charPositions[c - 'a'];
                        //int charCount = charPos[0];
                        //charPos += 1;

                        //int* left = std::lower_bound(charPos, charPos + charCount, l + 1);
                        //low = *left;
                        //int* right = std::prev(std::upper_bound(charPos, charPos + charCount, r - 1));
                        //high = *right;

                        // while (s[low] != s[l] && low <= high)
                        //     ++low;
                        // while (s[high] != s[l] && high >= low)
                        //     --high;
                        
                        if (low > high)
                            value += 2;
                        else if (low == high)
                            ++value;
                        else
                            value -= dp[low + 1][high - 1];
                    }

                    dp[l][r] = mod(value);
                }
            }
        }

        return dp[0][size - 1];
    }
};

int main(int argc, char* argv[])
{
    std::cout << Solution{}.countPalindromicSubsequences("bccb") << std::endl;
    //std::cout << Solution{}.countPalindromicSubsequences("bbccb") << std::endl;
    std::cout << Solution{}.countPalindromicSubsequences("aabaca") << std::endl;
    //std::cout << Solution{}.countPalindromicSubsequences("abcdabcdabcdabcdabcdabcdabcdabcddcbadcbadcbadcbadcbadcbadcbadcba") << std::endl;
    //std::cout << Solution{}.countPalindromicSubsequences("bcbacbabdcbcbdcbddcaaccdcbbcdbcabbcdddadaadddbdbbbdacbabaabdddcaccccdccdbabcddbdcccabccbbcdbcdbdaada") << std::endl;

    return 0;
}
