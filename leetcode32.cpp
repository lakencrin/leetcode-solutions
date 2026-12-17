#include <vector>
#include <string>
#include <string_view>
#include <algorithm>
#include <iostream>

class Solution2 {
public:
    int longestValidParentheses(std::string s) {
        std::vector<int> st{ -1 };
        st.reserve(s.size());
        int max = 0;

        for (int i = 0; i < s.size(); ++i)
        {
            if (s[i] == ')')
            {
                if (st.size() == 1)
                    st.front() = i;
                else
                {
                    st.pop_back();
                    max = std::max(max, i - st.back());
                }
            }
            else
            {
                st.push_back(i);
            }
        }
        return max;
    }
};

class Solution3 {
public:
    int longestValidParentheses(std::string s) {
        int left = 0;
        int right = 0;

        int max = 0;

        for (char& c : s)
        {
            int& value = (c == '(') ? left : right;
            ++value;
            if (left == right)
                max = std::max(max, left << 1);
            else if (left < right)
            {
                left = 0;
                right = 0;
            }
        }

        left = 0;
        right = 0;

        for (auto iter = s.crbegin(); iter != s.crend(); ++iter)
        {
            char const c = iter.operator*();

            int& value = (c == '(') ? left : right;
            ++value;
            if (left == right)
                max = std::max(max, left << 1);
            else if (left > right)
            {
                left = 0;
                right = 0;
            }
        }
        return max;
    }
};

class Solution {
public:
    int longestValidParentheses(std::string s) {
        std::vector<int> dp(s.size(), 0);

        int max = 0;
        for (int i = 1; i < dp.size(); ++i)
        {
            if (s[i] == ')')
            { 
                if (s[i - 1] == ')')
                {
                    int const prevBracketValue = dp[i - 1];
                    if (!prevBracketValue)
                        continue;

                    int const value = prevBracketValue + 2;
                    int const seqEndIndex = i + 1 - value;
                    int const prevSeqIndex = seqEndIndex - 1;
                    if (seqEndIndex < 0 || s[seqEndIndex] == ')')
                        continue;

                    int const prevSeqValue = prevSeqIndex < 0 ? 0 : dp[prevSeqIndex];
                    int const newValue = prevSeqValue + value;

                    max = std::max(max, newValue);
                    dp[i] = newValue;
                }
                else
                {
                    int const newValue = (i == 1) ? 2 : dp[i - 2] + 2;
                    max = std::max(max, newValue);

                    dp[i] = (i == 1) ? 2 : dp[i - 2] + 2;
                }
            }
        }

        return max;
    }
};

int main()
{
    Solution s;
    //std::cout << s.longestValidParentheses("(()") << std::endl;
    std::cout << s.longestValidParentheses("())") << std::endl;
    std::cout << s.longestValidParentheses(")())") << std::endl;
    std::cout << s.longestValidParentheses("()(())") << std::endl;
    std::cout << s.longestValidParentheses("(()())") << std::endl;
    //std::cout << s.longestValidParentheses(")()())") << std::endl;
    //std::cout << s.longestValidParentheses("") << std::endl;
    return 0;
}
