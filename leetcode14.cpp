#include <string>
#include <vector>
#include <iostream>

class Trie
{
    struct Node
    {
        uint16_t count = 0;
        char key = 0;
        Node* child = nullptr;

        Node()
        {}

        ~Node()
        {
            delete child;
        }
    };

    Node* _root;

public:
    Trie()
        : _root{ new Node }
    {}

    ~Trie()
    {
        delete _root;
    }

    void add(const std::string& value)
    {
        Node* currentNode = _root;
        ++currentNode->count;
        for (int i = 0; i < value.size(); ++i)
        {
            char const currentChar = value[i];
            char const nodeIndex = currentChar - 'a';
            if (currentNode->child)
            {
                if (currentNode->child->key == currentChar)
                {
                    currentNode = currentNode->child;
                    ++currentNode->count;
                }
                else
                    break;
            }
            else
            {
                currentNode->child = new Node;
                currentNode = currentNode->child;
                ++currentNode->count;
                currentNode->key = currentChar;
            }
        }
    }

    std::string common(int wordCount) const
    {
        Node* currentNode = _root;
        std::string result;
        while (true)
        {
            if (currentNode && currentNode->count == wordCount)
            {
                if (currentNode->key)
                   result.push_back(currentNode->key);
                currentNode = currentNode->child;
            }
            else
                return result;
        }
    }
};

class Solution
{
    public:
    std::string longestCommonPrefix(std::vector<std::string>& strs)
    {
        Trie trie;
        for (std::string& str : strs)
        {
            trie.add(str);
        }

        return trie.common(strs.size());
    }
};

int main(int argc, char* argv[])
{
    Solution s;
    std::cout << s.longestCommonPrefix(std::vector<std::string>{ "flower","flow","flight" }) << std::endl;
    std::cout << s.longestCommonPrefix(std::vector<std::string>{ "dog","racecar","car" }) << std::endl;
    std::cout << s.longestCommonPrefix(std::vector<std::string>{ "","b" }) << std::endl;
    std::cout << s.longestCommonPrefix(std::vector<std::string>{ "ab", "a" }) << std::endl;
    std::cout << s.longestCommonPrefix(std::vector<std::string>{ "" }) << std::endl;
    std::cout << s.longestCommonPrefix(std::vector<std::string>{ "a" }) << std::endl;
    return 0;
}
