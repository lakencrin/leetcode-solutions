#include <vector>
#include <algorithm>
#include <iostream>
#include <set>
#include <map>
#include <string>
#include <utility>

struct StrCompare : public std::greater<std::string>
{
    bool operator()(const std::string& left, const std::string& right)
    {
        return (left + right) > (right + left);

        //auto liter = left.begin();
        //auto riter = right.begin();

        //while (true)
        //{
        //    if (liter == left.end())
        //        return;
        //}
    }
};

class Solution {
public:
    std::string largestNumber(std::vector<int>& nums) {
        std::string res;
        std::vector<std::string> strNums;

        strNums.reserve(nums.size());
        for (int num : nums)
            strNums.emplace_back(std::to_string(num));

        std::sort(strNums.begin(), strNums.end(), StrCompare{});

        std::string result;
        for (std::string& str : strNums)
            result += str;

        if (result[0] == '0' && result.size() > 1)
        {
            int index = result.find_first_not_of('0', 1);
            if (index == -1)
                return "0";

            result.assign(result.data() + index - 1);
        }

        return result;
    }
};

int main()
{
    Solution s;
    std::cout << s.largestNumber(std::vector<int>{ 0, 0 }) << std::endl;
    //std::cout << s.largestNumber(std::vector<int>{ 3, 30, 34, 5, 9 }) << std::endl;

    return 0;
}