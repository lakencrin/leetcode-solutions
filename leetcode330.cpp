#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>


using int_t = int64_t;

// leetcode 330. Patching Array
class SolutionLong
{
public:
    int minPatches(std::vector<int>& nums, int n)
    {
        std::vector<std::pair<int_t, int_t>> intervals{ { 0, 0 } };
        for (int i = 0; i < nums.size(); ++i)
        {
            int_t curr = nums[i];

            std::vector<std::pair<int_t, int_t>> newIntervals = intervals;

            for (auto& interval : intervals)
                insert(newIntervals, std::make_pair(interval.first + curr, interval.second + curr));

            intervals.swap(newIntervals);
        }

        int patchCount = 0;
        while (true)
        {
            auto& firstInterval = intervals.front();
            if (firstInterval.first == 0 && firstInterval.second >= n)
                return patchCount;

            int_t firstMiss = firstInterval.second + 1;
            int_t newItem = firstMiss;

            std::vector<std::pair<int_t, int_t>> newIntervals = intervals;

            for (auto& interval : intervals)
                insert(newIntervals, std::make_pair(interval.first + newItem, interval.second + newItem));

            intervals.swap(newIntervals);
            ++patchCount;
        }
    }

    void insert(std::vector<std::pair<int_t, int_t>>& intervals, std::pair<int_t, int_t> interval)
    {
        auto leftIter = std::lower_bound(intervals.begin(), intervals.end(), interval.first - 1, [](const std::pair<int_t, int_t>& pair, int value)
            {
                return pair.second < value;
            });

        auto iter = leftIter;
        while (iter != intervals.end())
        {
            if (iter->second >= interval.first - 1 && iter->first <= interval.second + 1)
            {
                interval.first = std::min(iter->first, interval.first);
                interval.second = std::max(iter->second, interval.second);
            }
            else
                break;

            std::advance(iter, 1);
        }

        //if (leftIter != intervals.end() && interval.second >= leftIter->first - 1)
        //{
        //    interval.first = std::min(leftIter->first, interval.first);
        //    interval.second = std::max(leftIter->second, interval.second);


        //    auto rightIter = std::next(leftIter);
        //    if (rightIter != intervals.end() && rightIter->first - 1 <= interval.second)
        //    {
        //        interval.first = std::min(rightIter->first, interval.first);
        //        interval.second = std::max(rightIter->second, interval.second);

        //        intervals.erase(rightIter);
        //    }
        //    intervals.erase(leftIter);
        //}
        intervals.erase(leftIter, iter);

        auto insertIter = std::lower_bound(intervals.begin(), intervals.end(), interval.first - 1, [](const std::pair<int_t, int_t>& pair, int value)
            {
                return pair.second < value;
            });
        intervals.emplace(insertIter, interval);
    }
};

class Solution {
public:
    int minPatches(std::vector<int>& nums, int n)
    {
        size_t numIndex = 0;
        int patchCount = 0;
        int64_t currentEdge = 0;
        while (true)
        {
            if (currentEdge >= n)
                break;

            int64_t miss = currentEdge + 1;
            if (numIndex < nums.size())
            {
                int64_t currNum = nums[numIndex];
                int64_t newEdge = currentEdge + currNum;
                if (currNum <= miss && newEdge >= currNum)
                {
                    ++numIndex;
                    currentEdge += currNum;
                    continue;
                }
            }

            ++patchCount;
            currentEdge += miss;
        }
        return patchCount;
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.minPatches(std::vector<int>{ 1, 3 }, 6) << std::endl;
    std::cout << s.minPatches(std::vector<int>{ 1, 5, 10 }, 20) << std::endl;
    std::cout << s.minPatches(std::vector<int>{ 1, 2, 2 }, 5) << std::endl;
    std::cout << s.minPatches(std::vector<int>{ 1, 2, 31, 33 }, 2147483647) << std::endl;
    std::cout << s.minPatches(std::vector<int>{ 2, 4, 14, 18, 20, 25, 25, 35, 73, 94 }, 42) << std::endl;
    std::cout << s.minPatches(std::vector<int>{ 6, 37, 39, 55, 67, 92, 100, 105, 221, 242, 244, 253, 311, 330, 345, 361, 374, 403, 431, 444, 500, 623, 640, 672, 698, 734, 799, 802, 911, 945, 953, 985, 1025, 1047, 1049, 1053, 1118, 1148, 1260, 1300, 1319, 1361, 1380, 1404, 1405, 1433, 1434, 1518, 1526, 1535, 1582, 1598, 1620, 1637, 1685, 1748, 1778, 1806, 1816, 1884, 1932, 1944, 1955, 1989, 2009, 2062, 2072, 2075, 2080, 2088, 2103, 2112, 2191, 2223, 2260, 2301, 2306, 2347, 2388, 2432, 2452, 2501, 2593, 2596, 2607, 2624, 2658, 2672, 2690, 2695, 2709, 2734, 2793, 2807, 2818, 2853, 2884, 2922, 2930, 2995, 3064, 3166, 3180, 3188, 3269, 3292, 3439, 3451, 3557, 3581, 3656, 3657, 3671, 3691, 3730, 3743, 3818, 3885, 3975, 4008, 4083, 4092, 4092, 4165, 4190, 4245, 4246, 4328, 4352, 4373, 4384, 4407, 4487, 4504, 4535, 4575, 4666, 4667, 4723, 4725, 4750, 4786, 4807, 4813, 4846, 4881, 4957, 4988, 5018, 5020, 5048, 5083, 5090, 5109, 5132, 5179, 5192, 5209, 5227, 5485, 5554, 5565, 5586, 5613, 5614, 5640, 5675, 5708, 5754, 5764, 5806, 5822, 5827, 5881, 5901, 5915, 5964, 5972, 5988, 5990, 6010, 6035, 6067, 6090, 6110, 6130, 6194, 6206, 6308, 6324, 6351, 6363, 6428, 6466, 6497, 6517, 6599, 6602, 6613, 6667, 6683, 6686, 6699, 6714, 6750, 6787, 6814, 6840, 6850, 6877, 6894, 6914, 6921, 6927, 6929, 6949, 7029, 7038, 7101, 7111, 7127, 7209, 7211, 7211, 7278, 7281, 7316, 7381, 7403, 7455, 7508, 7558, 7676, 7678, 7762, 7764, 7786, 7803, 7932, 7959, 8044, 8060, 8075, 8081, 8094, 8118, 8191, 8215, 8294, 8324, 8340, 8365, 8373, 8437, 8478, 8497, 8502, 8533, 8540, 8584, 8592, 8602, 8670, 8701, 8751, 8799, 8799, 8800, 8825, 8948, 8965, 8997, 9079, 9110, 9169, 9169, 9203, 9212, 9218, 9294, 9302, 9316, 9331, 9341, 9358, 9375, 9404, 9452, 9470, 9487, 9523, 9536, 9613, 9623, 9739, 9740, 9767, 9790, 9921, 9993 }, 5467014) << std::endl;

    //std::vector<std::pair<int, int>> intervals{
    //    {0, 1},
    //    {5, 6},
    //    {10, 11},
    //    {15, 16},
    //};
    //s.insert(intervals, std::make_pair(2, 3));
    //s.insert(intervals, std::make_pair(7, 8));
    //s.insert(intervals, std::make_pair(12, 13));
    //s.insert(intervals, std::make_pair(17, 18));
    //s.insert(intervals, std::make_pair(4, 5));

	return 0;
}