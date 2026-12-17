#include <vector>
#include <algorithm>
#include <iostream>

class Solution {
public:
    void sortColors(std::vector<int>& nums) {
        if (nums.size() == 1)
            return;

        auto slow = nums.begin();
        auto fast = std::next(slow);

        int currentValue = 0;
        while (slow != nums.end())
        {
            if (*slow == currentValue)
            {
                std::advance(slow, 1);
                std::advance(fast, 1);
            }
            else
            {
                while (fast != nums.end() && *fast != currentValue)
                    std::advance(fast, 1);
                if (fast == nums.end())
                {
                    if (currentValue == 1 || slow == std::prev(nums.end()))
                        break;
                    else
                    {
                        fast = std::next(slow);
                        currentValue = 1;
                    }
                }
                else
                {
                    std::iter_swap(slow, fast);
                    std::advance(slow, 1);
                    std::advance(fast, 1);
                }
            }
        }
    }
};

int main()
{
    Solution s;
    //std::vector<int> input{ 2,0,2,1,1,0 };
    //std::vector<int> input{ 2,0,2,1,1,0 };
    //std::vector<int> input{ 2,0,1 };
    //std::vector<int> input{ 1,0 };
    //std::vector<int> input{ 0,1 };
    std::vector<int> input{ 0 };
    //std::vector<int> input{ 1 };
    //std::vector<int> input{ 2 };
    s.sortColors(input);
    
    for (int& i : input)
    {
        std::cout << i << ' ';
    }
    std::cout << std::endl;

    return 0;
}