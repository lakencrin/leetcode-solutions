#include <vector>
#include <iostream>

class Solution {
public:
    int maximalHistogram(const std::vector<int>& hist)
    {
        std::vector<std::pair<int, int>> s;
        int max = 0;
        int const size = hist.size();
        for (int i = 0; i < size; ++i)
        {
            int const height = hist[i];
            int startIndex = i;

            while (!s.empty())
            {
                auto& back = s.back();
                if (back.first < height)
                    break;
                
                int const total = (i - back.second) * back.first;
                max = std::max(max, total);
                startIndex = back.second;

                s.pop_back();
            }

            s.emplace_back(height, startIndex);
        }

        for (auto& back : s)
        {
            int const total = (size - back.second) * back.first;
            max = std::max(max, total);
        }
        return max;
    }

    int maximalRectangle(std::vector<std::vector<char>>& matrix) {
        int const colCount = matrix.front().size();
        int const rowCount = matrix.size();

        std::vector<int> hist(colCount, 0);

        int max = 0;

        for (int rowIndex = 0; rowIndex < rowCount; ++rowIndex)
        {
            auto& matrixRow = matrix[rowIndex];
            for (int colIndex = 0; colIndex < colCount; ++colIndex)
            {
                if (matrixRow[colIndex] == '1')
                    ++(hist[colIndex]);
                else
                    hist[colIndex] = 0;
            }

            max = std::max(max, maximalHistogram(hist));
        }

        return max;
    }
};

int main()
{
    Solution s;
    std::vector<int> input{ 3, 1, 3, 2, 2 };
    std::cout << s.maximalHistogram(input);
    return 0;
}