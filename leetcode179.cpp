#include <vector>
#include <iostream>

class Solution {
public:
    string largestNumber(vector<int>& nums) {
        std::string res;
        std::vector<std::string> strNums;
        
        strNums.reserve(nums.size());
        for (int num : nums)
            strNums.emplace_back(std::to_string(num));

        std::sort(strNums.begin(), strNums.end(), std::greater{});

        std::string result;
        for (std::string& str : strNums)
            result += str;

        return result;
    }
};
int main()
{
    Solution s;
    std::vector<int> input{ 3, 1, 3, 2, 2 };
    std::cout << s.maximalHistogram(input);
    return 0;
}