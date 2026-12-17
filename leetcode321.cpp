#include <vector>
#include <iostream>
#include <queue>

std::ostream& operator<<(std::ostream& out, const std::vector<int>& v);

// leetcode 321. Create Maximum Number
class Solution {
public:
    std::vector<int> result;
    std::vector<int> left;
    std::vector<int> right;
    std::vector<int> res;

    void filter(const std::vector<int>& nums, std::vector<int>& res, int k)
    {
        res.clear();
        if (k == 0)
            return;

        res.reserve(k);
        res.push_back(nums[0]);
        
        int drop = nums.size() - k;

        for (int i = 1; i < nums.size(); ++i)
        {
            while (drop > 0 && res.size() && nums[i] > res.back())
            {
                res.pop_back();
                --drop;
            }

            res.push_back(nums[i]);
        }
        while (drop > 0)
        {
            res.pop_back();
            --drop;
        }
    }

    std::vector<int> maxNumber(std::vector<int>& nums1, std::vector<int>& nums2, int k)
    {
        int const m = nums1.size();
        int const n = nums2.size();
        
        result.clear();
        result.resize(k, 0);

        int const mStart = std::max(0, k - n);
        int const mEnd = std::min(k, m);
        int const nStart = std::max(0, k - m);
        int const nEnd = std::min(k, n);
        int const count = mEnd - mStart + 1;


        for (int i = 0; i < count; ++i)
        {
            int mi = mStart + i;
            int ni = nEnd - i;

            filter(nums1, left, mi);
            filter(nums2, right, ni);

            merge(left, right);
        }

        return result;
    }

    void merge(const std::vector<int>& mVec, const std::vector<int>& nVec)
    {
        int k = mVec.size() + nVec.size();
        res.clear();
        res.reserve(k);

        auto mIter = mVec.begin();
        auto nIter = nVec.begin();
        while (true)
        {
            if (mIter != mVec.end() && nIter != nVec.end())
            {
                if (*mIter > *nIter)
                {
                    res.push_back(*mIter);
                    std::advance(mIter, 1);
                }
                else if (*mIter < *nIter)
                {
                    res.push_back(*nIter);
                    std::advance(nIter, 1);
                }
                else
                {
                    auto mNext = mIter;
                    auto nNext = nIter;
                    while (true)
                    {
                        std::advance(mNext, 1);
                        std::advance(nNext, 1);

                        if (mNext != mVec.end() && nNext != nVec.end())
                        {
                            if (*mNext > *nNext)
                            {
                                res.push_back(*mIter);
                                std::advance(mIter, 1);
                                break;
                            }
                            else if (*mNext < *nNext)
                            {
                                res.push_back(*nIter);
                                std::advance(nIter, 1);
                                break;
                            }
                        }
                        else if (mNext != mVec.end())
                        {
                            res.push_back(*mIter);
                            std::advance(mIter, 1);
                            break;
                        }
                        else
                        {
                            res.push_back(*nIter);
                            std::advance(nIter, 1);
                            break;
                        }
                    }
                }
            }
            else if (mIter != mVec.end())
            {
                res.push_back(*mIter);
                std::advance(mIter, 1);
            }
            else if (nIter != nVec.end())
            {
                res.push_back(*nIter);
                std::advance(nIter, 1);
            }
            else
                break;
        }
        
        for (int i = 0; i < k; ++i)
        {
            if (res[i] > result[i])
            {
                result.swap(res);
                break;
            }
            else if (res[i] < result[i])
            {
                break;
            }
        }
    }
};

int main()
{
    Solution s;
    std::cout << s.maxNumber(std::vector<int>{ 3, 4, 6, 5 }, std::vector<int>{ 9, 1, 2, 5, 8, 3 }, 5) << std::endl;
    std::cout << s.maxNumber(std::vector<int>{ 6, 7 }, std::vector<int>{ 6, 0, 4 }, 5) << std::endl;
    std::cout << s.maxNumber(std::vector<int>{ 3, 9 }, std::vector<int>{ 8, 9 }, 3) << std::endl;
    std::cout << s.maxNumber(std::vector<int>{ 6, 7, 5 }, std::vector<int>{ 4, 8, 1 }, 3) << std::endl;

    return 0;
}

std::ostream& operator<<(std::ostream& out, const std::vector<int>& v)
{
    for (int i : v)
        out << i << ' ';
    return out;
}