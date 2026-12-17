#include <vector>
#include <algorithm>
#include <iostream>

class Solution {
public:
    int removeDuplicates(std::vector<int>& nums) {
        std::vector<int>::iterator slow = nums.begin();
        std::vector<int>::iterator fast = slow;
        int counter = 0;

        std::vector<int>::iterator const numsEnd = nums.end();
        int currentMax = -1000;
        while (fast < numsEnd)
        {
            int const value = *slow;
            if (currentMax >= value)
            {
                while (fast < numsEnd && *fast <= currentMax)
                    ++fast;

                if (fast < numsEnd)
                {
                    std::iter_swap(slow, fast);
                    currentMax = *slow;
                    ++counter;
                }
                else
                    break;
            }
            else
            {
                currentMax = value;
                
                ++counter;
                std::advance(fast, 1);
            }

            std::advance(slow, 1);
        }   

        return counter;
    }
};

int main()
{
    Solution s;
    std::vector<int> input{ 1, 2 };
    std::swap(*input.begin(), *(input.begin() + 1));
    //int left = s.removeDuplicates(input);

    //std::cout << left << std::endl;
    for (int& i : input)
    {
        std::cout << i << ' ';
    }
    std::cout << std::endl;

    return 0;
}