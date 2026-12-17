#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <regex>
#include <array>
#include <stack>
#include <set>
#include <bitset>


static const int DEFAULT = 0xffffff;
static const int INVALID_VALUE = -1;

static inline void setBit(int& mask, int bit)
{
    mask |= (1 << bit);
}

static inline bool getBit(int mask, int bit)
{
    return mask & (1 << bit);
}

static inline void clearBit(int& mask, int bit)
{
    mask &= ~(1 << bit);
}

// leetcode 691. Stickers to Spell Word
class Solution
{
public:
    int minStickers(std::vector<std::string>& stickers, std::string target)
    {
        std::array<std::array<int, 16>, 26> targetLetters{};

        int mask = 0;
        for (int i = 0; i < target.size(); ++i)
        {
            char c = target[i];
            int cIndex = c - 'a';
            int& currIndex = targetLetters[cIndex][0];
            currIndex += 1;
            targetLetters[cIndex][currIndex] = i;

            mask = (mask << 1) + 1;
        }

        int stateCount = (1 << target.size());
        
        std::vector<int> dp(stateCount);
        dp[0] = 0;

        for (int i = 1; i < stateCount; ++i)
        {
            int value = DEFAULT;
            for (const std::string& sticker : stickers)
            {
                int newMask = i;
                for (char c : sticker)
                {
                    const auto& letterInfo = targetLetters[c - 'a'];
                    if (int letterCount = letterInfo[0])
                    {
                        for (int j = 1; j < letterCount + 1; ++j)
                        {
                            if (getBit(newMask, letterInfo[j]))
                            {
                                clearBit(newMask, letterInfo[j]);
                                break;
                            }
                        }
                    }
                }

                if (newMask == i)
                    continue;

                if (int newMaskCount = dp[newMask]; newMaskCount != INVALID_VALUE)
                    value = std::min(value, 1 + newMaskCount);
            }

            dp[i] = value;

            if (value == DEFAULT)
                return INVALID_VALUE;
        }

        return dp.back();
    }
};

int main(int argc, char* argv[])
{
    std::cout << Solution{}.minStickers(std::vector<std::string>{ "with", "example", "science" }, "thehat") << std::endl;
    std::cout << Solution{}.minStickers(std::vector<std::string>{ "notice", "possible" }, "basicneed") << std::endl;
    std::cout << Solution{}.minStickers(std::vector<std::string>{ "seven", "old", "stream", "century", "energy", "period", "an", "proper", "together", "sight", "carry", "milk", "appear", "winter", "field", "rather", "caught", "danger", "lake", "shall", "machine", "few", "other", "test", "got", "wing", "map", "finish", "though", "observe", "log", "they", "foot", "path", "eat", "glad", "must", "bar", "did", "of", "clear", "work", "rule", "quotient", "produce", "clean", "wild", "grass", "example", "left" }, "weresurprise") << std::endl;

    return 0;
}
