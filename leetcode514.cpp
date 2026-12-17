#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

// leetcode 514. Freedom Trail
class Solution
{

public:
    int dp[101][101];
    std::vector<int> transitions[26];

    int distance(int left, int right)
    {
        int x = std::abs(left - right);
        return std::min(x, static_cast<int>(ring.size()) - x);
    }

    std::string_view ring;
    std::string_view key;

    int findRotateSteps(std::string ring, std::string key)
    {
        this->ring = ring;
        this->key = key;

        for (int charIndex = 0; charIndex < ring.size(); ++charIndex)
            transitions[ring[charIndex] - 'a'].push_back(charIndex);

        return recurse(0, 0) + key.size();
    }

    int recurse(int ringIndex, int keyIndex)
    {
        if (keyIndex == key.size())
            return 0;

        if (int value = dp[ringIndex][keyIndex]; value != 0)
            return dp[ringIndex][keyIndex];

        int min = 100000;
        for (int rIndex : transitions[key[keyIndex] - 'a'])
        {
            if (ring[rIndex] == key[keyIndex])
            {
                int dist = distance(rIndex, ringIndex);
                int val = dist + recurse(rIndex, keyIndex + 1);
                min = std::min(val, min);
            }
        }

        dp[ringIndex][keyIndex] = min;
        return min;
    }
};

int main(int argc, char* argv[])
{
    std::cout << Solution{}.findRotateSteps("godding", "gd") << std::endl;
    std::cout << Solution{}.findRotateSteps("godding", "godding") << std::endl;

    return 0;
}
