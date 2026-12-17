#include <vector>
#include <limits>
#include <iostream>
#include <utility>

class SolutionNaive
{
public:
    int _recursive(const std::vector<int>& input, int left, int right)
    {
        if (left + 1 == right)
            return 0;

        int min = std::numeric_limits<int>::max();
        for (int i = left + 1; i < right; ++i)
        {
            int const leftMin = _recursive(input, left, i);
            int const rightMin = _recursive(input, i, right);

            int const currentSum = input[left] * input[i] * input[right];
            int const totalSum = currentSum + leftMin + rightMin;

            if (totalSum < min)
                min = totalSum;
        }
        return min;
    }

    int solve(const std::vector<int>& input)
    {
        int const matrixCount = input.size() - 1;
        return _recursive(input, 0, input.size() - 1);
    }
};

class SolutionTopDown
{
    std::vector<int> _input;
    std::vector<std::vector<int>> _memo;

public:
    int _recursive(int left, int right)
    {
        if (left + 1 == right)
            return 0;

        if (int memo = _memo[left][right])
            return memo;

        int min = std::numeric_limits<int>::max();
        for (int i = left + 1; i < right; ++i)
        {
            int const leftMin = _recursive(left, i);
            int const rightMin = _recursive(i, right);

            int const currentSum = _input[left] * _input[i] * _input[right];
            int const totalSum = currentSum + leftMin + rightMin;

            if (totalSum < min)
                min = totalSum;
        }
        _memo[left][right] = min;
        return min;
    }

    explicit SolutionTopDown(std::vector<int>&& input)
        : _input{ std::move(input) }
    {}

    explicit SolutionTopDown(const std::vector<int>& input)
        : _input{ input }
    {}
    
    int solve(const std::vector<int>& input)
    {
        int const matrixCount = input.size() - 1; 
        _memo.resize(matrixCount, std::vector<int>(matrixCount, -1));

        return _recursive(0, matrixCount);
    }
};

class Solution
{
    std::vector<int> _input;
    std::vector<std::vector<int>> _memo;

public:
    int _recursive(int left, int right)
    {
        if (left + 1 == right)
            return 0;

        if (int memo = _memo[left][right])
            return memo;

        int min = std::numeric_limits<int>::max();
        for (int i = left + 1; i < right; ++i)
        {
            int const leftMin = _recursive(left, i);
            int const rightMin = _recursive(i, right);

            int const currentSum = _input[left] * _input[i] * _input[right];
            int const totalSum = currentSum + leftMin + rightMin;

            if (totalSum < min)
                min = totalSum;
        }
        _memo[left][right] = min;
        return min;
    }

    explicit Solution(std::vector<int>&& input)
        : _input{ std::move(input) }
    {}

    explicit Solution(const std::vector<int>& input)
        : _input{ input }
    {}

    int solve()
    {
        int const matrixCount = _input.size() - 1;
        _memo.resize(_input.size(), std::vector<int>(_input.size(), 0));

        for (int i = 2; i < _input.size(); ++i)
        {
            for (int j = 0; j < _input.size() - i; ++j)
            {
                int memo = 0;
                int min = std::numeric_limits<int>::max();

                for (int k = j + 1; k < j + i; ++k)
                {
                    int cur = _memo[j][k] + _memo[k][j + i] + _input[j] * _input[k] * _input[j + i];
                    if (cur < min)
                        min = cur;
                }
                _memo[j][j + i] = min;
            }
        }

        return _memo[0][_input.size() - 1];
    }
};

int main(int argc, char* argv[])
{
    std::vector<int> input{ 1, 2, 3, 4, 3 };
    Solution s{ std::move(input) };

    int const result = s.solve();
    std::cout << result << std::endl;

    return 0;
}