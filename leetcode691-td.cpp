#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <regex>
#include <array>
#include <stack>
#include <set>
#include <bitset>


constexpr size_t CharMapSize = 27;
constexpr size_t LetterCount = 26;
using CharMap = std::array<uint8_t, CharMapSize>;
struct CharMapHash
{
    std::size_t operator()(const CharMap& charMap) const
    {
        std::size_t hash = 0;
        for (uint8_t count : charMap)
        {
            hash ^= static_cast<std::size_t>(count) + 0x9e3779b9 + (hash << 6) + (hash >> 2);
        }
        return hash;
    }
};


// leetcode 691. Stickers to Spell Word
class Solution
{
    static bool isCharMapEmpty(const CharMap& charMap)
    {
        return !charMap[LetterCount];
    }

public:
    std::vector<CharMap> stickerMaps;
    std::unordered_map<CharMap, int, CharMapHash> dp;

    int minStickers(std::vector<std::string>& stickers, std::string target)
    {
        CharMap targetCharMap{};
        for (char c : target)
        {
            ++targetCharMap[c - 'a'];
            ++targetCharMap[LetterCount];
        }

        for (auto& sticker : stickers)
        {
            CharMap map{};
            for (char c : sticker)
                if (targetCharMap[c - 'a'])
                {
                    ++map[c - 'a'];
                    ++map[LetterCount];
                }

            bool flag = true;
            for (auto& stickerMap : stickerMaps)
            {
                flag = false;
                for (int i = 0; i < LetterCount; ++i)
                {
                    if (map[i] > stickerMap[i])
                    {
                        flag = !flag;
                        break;
                    }
                }

                if (!flag)
                    break;
            }

            if (flag)
                stickerMaps.emplace_back(map);
        }

        return recurse(targetCharMap);
    }

    int recurse(const CharMap& target)
    {
        if (isCharMapEmpty(target))
            return 0;

        if (auto iter = dp.find(target); iter != dp.end())
            return iter->second;

        int count = 10000;
        for (int i = 0; i < stickerMaps.size(); ++i)
        {
            const CharMap& sticker = stickerMaps[i];
            CharMap newTarget = target;

            bool has = false;
            for (int j = 0; j < LetterCount; ++j)
            {
                if (sticker[j] && newTarget[j])
                {
                    int diff = newTarget[j] - std::max(0, newTarget[j] - sticker[j]);
                    newTarget[j] -= diff;
                    newTarget[LetterCount] -= diff;
                    has = true;
                }
            }

            if (has)
            {
                if (int nextCount = recurse(newTarget); nextCount != -1)
                    count = std::min(count, 1 + nextCount);
            }
        }

        count = count == 10000 ? -1 : count;
        dp[target] = count;
        return count;
    }
};

int main(int argc, char* argv[])
{
    //std::cout << Solution{}.minStickers(std::vector<std::string>{ "with", "example", "science" }, "thehat") << std::endl;
    std::cout << Solution{}.minStickers(std::vector<std::string>{ "seven", "old", "stream", "century", "energy", "period", "an", "proper", "together", "sight", "carry", "milk", "appear", "winter", "field", "rather", "caught", "danger", "lake", "shall", "machine", "few", "other", "test", "got", "wing", "map", "finish", "though", "observe", "log", "they", "foot", "path", "eat", "glad", "must", "bar", "did", "of", "clear", "work", "rule", "quotient", "produce", "clean", "wild", "grass", "example", "left" }, "weresurprise") << std::endl;
    //std::cout << Solution{}.minStickers(std::vector<std::string>{ "notice", "possible" }, "basicneed") << std::endl;

    return 0;
}
