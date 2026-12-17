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

    int charMap[26];

    Trie()
        : root{ new Node }
        , charMap{}
    {
    }

    void addWord(const std::string& s, int key)
    {
        Node* curr = root;
        for (char c : s)
        {
            addChar(c);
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

    Node* wordNode(const std::string_view& s)
    {
        Node* curr = root;
        for (char c : s)
        {
            addChar(c);
            Node* child = curr->child(c);
            if (!child)
                return nullptr;

            curr = child;
        }
        return curr;
    }

    int wordLevel(const std::string_view& s)
    {
        int level = 0;
        Node* curr = root;
        for (char c : s)
        {
            addChar(c);
            Node* child = curr->child(c);
            if (!child)
                return -1;

            curr = child;
            ++level;
        }
        return curr->isKey ? level : -1;
    }

    inline void addChar(char c)
    {
        ++charMap[c - 'a'];
    }

    inline bool hasChar(char c)
    {
        return charMap[c - 'a'];
    }
};


class Solution
{
public:
    Trie trie;
    std::deque<int> q;
    std::vector<int> dp;
    std::string s;
    bool totalReturn = false;

    bool recurse(int index)
    {
        if (index == s.size())
            return true;

        Trie::Node* curr = trie.root;

        for (int i = index; i < s.size(); ++i)
        //for (auto iter = s.begin(); iter != s.end(); ++iter)
        {
            //char const c = *iter;
            char const c = s[i];
            //if (!trie.hasChar(c))
            //{
            //    totalReturn = true;
            //    return false;
            //}

            Trie::Node* node = curr->child(c);
            if (!node)
                return false;

            curr = node;
            if (!node->isKey)
                continue;

            q.push_back(node->key);
            if (recurse(i + 1))
                return true;
            else
            {
                if (totalReturn)
                    return false;
         
                q.pop_back();
            }
        }

        return false;
    }

    bool wordBreak(std::string _s, std::vector<std::string>& wordDict) {
        int wordKey = 0;
        for (std::string& word : wordDict)
            trie.addWord(word, wordKey++);

        s.swap(_s);
        dp.resize(s.size() + 1, 0);
        dp[s.size()] = 1;


        //std::set<std::string> wordSet;
        // for (std::string& word : wordDict)
        //     wordSet.insert(word);

        //return recurse(s, wordDict, wordSet, 0);

        for (int i = s.size() - 1; i >= 0; --i)
        {
            Trie::Node* curr = trie.root;
            int level = 0;
            for (int j = i; j < s.size(); ++j)
            {
                Trie::Node* child = curr->child(s[j]);
                if (!child)
                {
                    level = -1;
                    break;
                }
                
                ++level;
                curr = child;
                if (curr->isKey)
                {
                    bool prevTrue = !!dp[i + level];
                    if (prevTrue)
                    {
                        dp[i] = 1;
                        continue;
                    }
                }
            }
        }

        return !!dp[0];
    }
};

int main(int argc, char* argv[])
{
    //std::cout << std::boolalpha << Solution{}.wordBreak("leetcode", std::vector<std::string>{ "leet", "code" }) << std::endl;
    //std::cout << std::boolalpha << Solution{}.wordBreak("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaab", std::vector<std::string>{ "a" }) << std::endl;
    //std::cout << std::boolalpha << Solution{}.wordBreak("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaabaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", std::vector<std::string>{ "aa", "aaa", "aaaa", "aaaaa", "aaaaaa", "aaaaaaa", "aaaaaaaa", "aaaaaaaaa", "aaaaaaaaaa", "ba" }) << std::endl;
    //std::cout << std::boolalpha << Solution{}.wordBreak("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaabaabaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa", std::vector<std::string>{ "aa", "aaa", "ba" }) << std::endl;
    std::cout << std::boolalpha << Solution{}.wordBreak("abcd", std::vector<std::string>{ "a", "abc", "b", "cd" }) << std::endl;

	return 0;
}