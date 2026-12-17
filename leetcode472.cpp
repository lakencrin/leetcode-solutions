#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

// leetcode 472. Concatenated Words
using TrieIndex = int;
using ChildArray = TrieIndex[26];
class Trie
{
    static const int symbolCount = 100001;
    static TrieIndex childBufferIndex;
    static ChildArray childBuffer[symbolCount];
    static uint8_t isKeyBuffer[symbolCount];

    static TrieIndex createTrieIndex()
    {
        std::memset(childBuffer + childBufferIndex, 0, sizeof(ChildArray));
        isKeyBuffer[childBufferIndex] = 0;
        return childBufferIndex++;
    }
public:
    static void resetBufferIndex()
    {
        Trie::childBufferIndex = 0;
    }

    TrieIndex root;

    Trie()
        : root{ createTrieIndex() }
    {}

    inline void addString(const std::string& s)
    {
        TrieIndex curr = root;
        for (char c : s)
        {
            if (hasChild(curr, c))
                curr = child(curr, c);
            else
                curr = addChild(curr, c);
        }

        isKeyBuffer[curr] = 1;
    }

    inline bool hasChild(TrieIndex index, char c)
    {
        return !!child(index, c);
    }

    inline TrieIndex child(TrieIndex index, char c)
    {
        return childBuffer[index][c - 'a'];
    }

    inline TrieIndex addChild(TrieIndex index, char c)
    {
        TrieIndex child = createTrieIndex();
        childBuffer[index][c - 'a'] = child;
        return child;
    }

    inline bool isKey(TrieIndex index)
    {
        return isKeyBuffer[index] == 1;
    }
};
/*static*/ TrieIndex Trie::childBufferIndex{};
/*static*/ ChildArray Trie::childBuffer[symbolCount]{};
/*static*/ uint8_t Trie::isKeyBuffer[symbolCount]{};

class Solution {
public:
    std::vector<int> dp;

    std::vector<std::string> findAllConcatenatedWordsInADict(std::vector<std::string>& words)
    {
        Trie::resetBufferIndex();

        Trie trie;
        std::sort(words.begin(), words.end(), [](const std::string& left, const std::string& right) { return left.size() < right.size(); });
        std::vector<std::string> result;

        for (std::string& w : words)
        {
            dp.assign(w.size() + 1, -1);
            dp[w.size()] = 1;

            if (recurse(w, 0, trie) > 2)
                result.emplace_back(w);
         
            trie.addString(w);
        }

        return result;
    }

    int recurse(const std::string& string, int index, Trie& trie)
    {
        if (index >= string.size())
            return 1;
        if (dp[index] != -1)
            return dp[index];

        TrieIndex curr = trie.root;
        for (int j = index; j < string.size(); ++j)
        {
            if (trie.hasChild(curr, string[j]))
            {
                curr = trie.child(curr, string[j]);
                if (trie.isKey(curr))
                {
                    if (int value = recurse(string, j + 1, trie))
                    {
                        dp[index] = 1 + value;
                        return 1 + value;
                    }
                }
            }
            else
            {
                dp[index] = 0;
                return 0;
            }
        }
        dp[index] = 0;
        return 0;
    }
};


int main(int argc, char* argv[])
{
    Solution s;
    std::vector<std::string> result;
    
    result = s.findAllConcatenatedWordsInADict(std::vector<std::string>{ "a", "b", "ab", "abc" });
    for (auto& s : result)
        std::cout << s << std::endl;

    //result = s.findAllConcatenatedWordsInADict(std::vector<std::string>{ "cat", "dog", "catdog" });
    //for (auto& s : result)
    //    std::cout << s << std::endl;

    //result = s.findAllConcatenatedWordsInADict(std::vector<std::string>{ "ratcatdogcat", "cat", "cats", "catsdogcats", "dog", "dogcatsdog", "hippopotamuses", "rat"  });
    //for (auto& s : result)
    //    std::cout << s << std::endl;
	
    return 0;
}
