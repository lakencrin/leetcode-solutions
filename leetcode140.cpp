#include <vector>
#include <string>
#include <iostream>
#include <queue>

class Trie
{
public:
    struct Node
    {
        Node* children[26];
        char c;
        bool isKey;
        int key;

        Node(char _c = 0)
        {
            std::memset(this, 0, sizeof(Node));
            c = _c;
            key = -1;
        }

        inline bool hasChild(char c)
        {
            return !!children[c - 'a'];
        }

        inline Node* child(char c)
        {
            return children[c - 'a'];
        }

        inline void setChild(char c, Node* child)
        {
            children[c - 'a'] = child;
        }

    };

    Node* root;

    Trie()
        : root{ new Node }
    {
    }

    void addWord(const std::string& s, int key)
    {
        Node* curr = root;
        for (char c : s)
        {
            Node* child = curr->child(c);
            if (!child)
            {
                child = new Node{ c };
                curr->setChild(c, child);
            }
            curr = child;
        }
        curr->isKey = true;
        curr->key = key;
    }
};


class Solution
{
public:
    Trie trie;
    std::deque<int> q;
    std::string s;
    std::vector<std::vector<int>> res;

    void recurse(int index)
    {
        if (index == s.size())
        {
            res.emplace_back(q.begin(), q.end());
            return;
        }

        Trie::Node* curr = trie.root;

        for (int i = index; i < s.size(); ++i)
        {
            char const c = s[i];

            Trie::Node* node = curr->child(c);
            if (!node)
                return;

            curr = node;
            if (!node->isKey)
                continue;

            q.push_back(node->key);
            recurse(i + 1);
            q.pop_back();
        }
    }

    std::vector<std::string> wordBreak(std::string _s, std::vector<std::string>& wordDict) {

        int wordKey = 0;
        for (std::string& word : wordDict)
            trie.addWord(word, wordKey++);

        s.swap(_s);
        recurse(0);

        std::vector<std::string> result;
        result.reserve(res.size());
        for (auto& indices : res)
        {
            std::string r;
            for (auto index : indices)
            {
                r += wordDict[index];
                r.push_back(' ');
            }

            r.pop_back();
            result.emplace_back(r);
        }
        return result;
    }
};

int main(int argc, char* argv[])
{
    //std::cout << std::boolalpha << Solution{}.wordBreak("leetcode", std::vector<std::string>{ "leet", "code" }) << std::endl;
    //std::cout << std::boolalpha << Solution{}.wordBreak("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaab", std::vector<std::string>{ "a" }) << std::endl;
    //std::cout << std::boolalpha << Solution{}.wordBreak("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaabaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", std::vector<std::string>{ "aa", "aaa", "aaaa", "aaaaa", "aaaaaa", "aaaaaaa", "aaaaaaaa", "aaaaaaaaa", "aaaaaaaaaa", "ba" }) << std::endl;
    //std::cout << std::boolalpha << Solution{}.wordBreak("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaabaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", std::vector<std::string>{ "aa", "aaa", "ba" }) << std::endl;
    auto result = Solution{}.wordBreak("catsanddog", std::vector<std::string>{ "cat", "cats", "and", "sand", "dog" });
    //auto result = Solution{}.wordBreak("abcd", std::vector<std::string>{ "a", "abc", "b", "cd" });
    for (auto& r : result)
    {
        std::cout << std::boolalpha << r << std::endl;

    }

	return 0;
}