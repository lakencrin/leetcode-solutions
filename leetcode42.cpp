#include <vector>
#include <algorithm>
#include <iostream>

class Solution {
public:
    int trap(std::vector<int>& height) {
        int value = 0;

        auto left = height.begin();
        auto right = std::prev(height.end());

        int maxL = *left;
        int maxR = *right;

        while (left != right)
        {
            int currentMinimum = std::min(maxL, maxR);
            int currentWater = 0;
            if (maxL > maxR)
            {
                std::advance(right, -1);
                //maxR = *right > maxR ? *right : maxR;
                currentWater = currentMinimum - *right;
            }
            else
            {
                std::advance(left, 1);
                //maxL = *left > maxL ? *left : maxL;
                currentWater = currentMinimum - *left;
            }

            if (currentWater >= 0)
                value += currentWater;

            if (*left > maxL)
                maxL = *left;
            if (*right > maxR)
                maxR = *right;
        }

        return value;
    }
};

int main()
{
    Solution s;
    //std::vector<int> height{ 9,6,8,8,5,6,3 }; // 3
    //std::vector<int> height{ 4,2,3 }; // 1
    //std::vector<int> height{ 4,2,0,3,2,5 }; // 9
    //std::vector<int> height{ 0,1,0,2,1,0,1,3,2,1,2,1 }; // 6
    //std::vector<int> height{ 0,3,2,1,2,1 }; // 1
    //std::vector<int> height{ 0,1,2,0,3,0,1,2,0,0,4,2,1,2,5,0,1,2,0,2 }; // 26

    int result = s.trap(height);
    std::cout << result << std::endl;

    return 0;
}

//class Solution {
//public:
//    int trap(std::vector<int>& height) {
//        int value = 0;
//
//        auto slow = height.begin();
//        auto fast = height.begin();
//
//        while (fast != height.end())
//        {
//            int const leftHeight = *slow;
//            std::advance(fast, 1);
//            //int heightSum = leftHeight;
//
//            std::vector<int>::iterator candidate = height.end();
//            while (fast != height.end())
//            {
//                auto const prevFast = std::prev(fast);
//                auto const nextFast = std::next(fast);
//                int const next = nextFast == height.end() ? 0 : *nextFast;
//                if (*fast >= *prevFast && *fast >= next)
//                    candidate = fast;
//
//                if (*fast >= leftHeight)
//                    break;
//
//                std::advance(fast, 1);
//            }
//
//            auto right = fast == height.end() 
//                ? (candidate == height.end() ? std::prev(height.end()) : candidate)
//                : fast;
//
//            int const rightHeight = *right;
//
//#ifdef _DEBUG
//            auto leftDist = std::distance(height.begin(), slow);
//            auto rightDist = std::distance(height.begin(), right);
//            std::cout << leftDist << '(' << leftHeight << ')';
//            std::cout << '\t';
//            std::cout << rightDist << '(' << rightHeight << ')';
//#endif
//            int const maxHeight = std::min(leftHeight, rightHeight);
//
//            if (maxHeight > 0)
//            {
//                int sum = 0;
//                for (auto iter = slow; iter < right; ++iter)
//                {
//                    if (*iter >= maxHeight)
//                        continue;
//
//                    sum += maxHeight - *iter;
//                }
//                value += sum;
//#ifdef _DEBUG
//                std::cout << '\t' << sum;
//#endif
//            }
//                
//            slow = fast;
//
//#ifdef _DEBUG
//            std::cout << '\n';
//#endif
//        }
//
//        return value;
//    }
//};