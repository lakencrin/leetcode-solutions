#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>

// leetcode 135. Candy

class Solution {
public:
    int candy(std::vector<int>& ratings) {
        
        uint64_t const count = ratings.size();

        uint64_t i = 0;
        uint64_t currIndexCandy = 1;
        uint64_t sum = 0;

        while (i < count)
        {
            uint64_t startIndex = i;

            while (i + 1 < count && ratings[i] < ratings[i + 1])
                ++i;

            if (i > startIndex)
            {
                std::cout << startIndex << ">>>>" << i << std::endl;
                uint64_t count = i - startIndex;
                sum += (currIndexCandy + currIndexCandy + (count - 1)) * count / 2;

                currIndexCandy = currIndexCandy + count;
            }

            startIndex = i;
            while (i + 1 < count && ratings[i] > ratings[i + 1])
                ++i;
            if (i > startIndex)
            {
                std::cout << startIndex << "<<<<" << i << std::endl;
                uint64_t count = i - startIndex;
                uint64_t curr = std::max(currIndexCandy, count + 1);
                sum += curr + (2 + count) * (count - 1) / 2;
                currIndexCandy = 1;
            }

            startIndex = i;
            while (i + 1 < count && ratings[i] == ratings[i + 1])
                ++i;
            if (i > startIndex)
            {
                uint64_t count = i - startIndex + 1;
                std::cout << startIndex << "====" << i << std::endl;
                sum += currIndexCandy;
                if (count > 2)
                    sum += (count - 2);
                currIndexCandy = 1;
            }
         
            if (i == count - 1)
            {
                sum += currIndexCandy;
                break;
            }
        }
        return sum;
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    //std::cout << s.candy(std::vector<int>{29,51,87,87,72,12}) << std::endl;

    //std::cout << s.candy(std::vector<int>{ 1, 0, 2 }) << std::endl;
    //std::cout << s.candy(std::vector<int>{ 1, 2, 2 }) << std::endl;
    //std::cout << s.candy(std::vector<int>{ 29, 51, 87, 87, 72, 12 }) << std::endl;
    //std::cout << s.candy(std::vector<int>{ 1, 2, 3, 3, 2, 1 }) << std::endl;
    //std::cout << s.candy(std::vector<int>{ 1, 2, 4, 7, 7, 7, 4, 3, 2, 1 }) << std::endl;
    std::cout << s.candy(std::vector<int>{ 1, 3, 4, 5, 2 }) << std::endl;

	return 0;
}