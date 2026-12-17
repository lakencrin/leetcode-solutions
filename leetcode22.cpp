#include <vector>
#include <string>
#include <iostream>

class Solution
{
    std::vector<std::string> result;

    void _recurse(int left, int right, int max, char* buffer)
    {
        if (right == max)
        {
            result.emplace_back(buffer);
            return;
        }

        int const index = left + right;
        if (left < max)
        {
            buffer[index] = '(';
            _recurse(left + 1, right, max, buffer);
            buffer[index] = 0;
        }

        if (left > right)
        {
            buffer[index] = ')';
            _recurse(left, right + 1, max, buffer);
            buffer[index] = 0;
        }
    }

public:
    std::vector<std::string> generateParenthesis(int n)
    {
        char buffer[17];
        buffer[n * 2] = 0;
        result.reserve(1500);

        _recurse(0, 0, n, buffer);

        return result;
    }
};
int main(int argc, char* argv[])
{
    Solution s;
    std::vector<std::string> result = s.generateParenthesis(6);
    for (auto& s : result)
    {
        std::cout << s << std::endl;
    }

	return 0;
}