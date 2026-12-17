#include <vector>
#include <string>
#include <string_view>
#include <algorithm>
#include <iostream>

class Solution2 {
public:
    bool _recurse(const std::string_view& s, const std::string_view& p)
    {
        if (p.size() == 0 && s.size() == 0)
            return true;
        if (p.size() == 0)
            return false;

        if (p.size() == 1 || p[1] != '*')
        {
            char const patternChar = p[0];
            if (patternChar == '.' || s[0] == patternChar)
                return _recurse(std::string_view{ s.data() + 1, s.size() - 1 }, std::string_view{ p.data() + 1, p.size() - 1 });
            else
                return false;
        }

        if (_recurse(std::string_view{ s.data(), s.size() }, std::string_view{ p.data() + 2, p.size() - 2 }))
            return true;
        
        char const patternChar = p[0];
        int sourceStringIndex = -0;
        int const sourceSize = static_cast<int>(s.size());

        while (sourceStringIndex < sourceSize)
        {
            if (patternChar == '.' || s[sourceStringIndex] == patternChar)
            {
                bool success = _recurse(std::string_view{ s.data() + sourceStringIndex + 1, s.size() - sourceStringIndex - 1 }, std::string_view{ p.data() + 2, p.size() - 2 });
                if (success)
                    return true;
            }
            else
                break;

            ++sourceStringIndex;
        }
        return false;
    }

    bool isMatch(std::string s, std::string p) {
        return _recurse(s, p);
    }
};

class Solution {
    std::string s;
    std::string p;
    std::vector<std::vector<uint8_t>> dp;

    bool _recurse(size_t si, size_t pi)
    {
        if (si >= s.size() && pi >= p.size())
            return true;
        if (pi >= p.size())
            return false;

        uint8_t& cacheValue = dp[si][pi];
        if (cacheValue != 0xff)
            return !!cacheValue;

        if ((pi + 1) >= p.size() || p[pi + 1] != '*')
        {
            if (si >= s.size())
            {
                cacheValue = false;
                return false;
            }

            char const patternChar = p[pi];
            bool success = false;
            if (patternChar == '.' || s[si] == patternChar)
                success = _recurse(si + 1, pi + 1);

            cacheValue = success;
            return success;
        }

        if (_recurse(si, pi + 2))
        {
            cacheValue = true;
            return true;
        }
        
        char const patternChar = p[pi];
        int sourceStringIndex = 0;
        bool success = false;
        while (si + sourceStringIndex < s.size())
        {
            if (patternChar == '.' || s[si + sourceStringIndex] == patternChar)
            {
                success = _recurse(si + sourceStringIndex + 1, pi + 2);
                if (success)
                    break;
            }
            else
                break;

            ++sourceStringIndex;
        }
        cacheValue = success;
        return cacheValue;
    }

public:
    bool isMatch(std::string s, std::string p) {
        this->s = s;
        this->p = p;

        dp.clear();
        dp.resize(s.size() * 2, std::vector<uint8_t>(p.size() * 2, 0xff));

        return _recurse(0, 0);
    }
};

int main()
{
    Solution s;
    std::cout << std::boolalpha << s.isMatch("aa", "a") << std::endl;
    std::cout << std::boolalpha << s.isMatch("aa", "a*") << std::endl;
    std::cout << std::boolalpha << s.isMatch("greedy", ".*e.*dy*") << std::endl;
    std::cout << std::boolalpha << s.isMatch("mississippi", "mis*is*p*.") << std::endl;
    std::cout << std::boolalpha << s.isMatch("a", "ab*") << std::endl;
    std::cout << std::boolalpha << s.isMatch("bccbbabcaccacbcacaa", ".*b.*c*.*.*.c*a*.c") << std::endl;

    return 0;
}