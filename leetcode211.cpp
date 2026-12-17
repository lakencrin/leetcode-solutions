#include <string>
#include <vector>
#include <iostream>

class WordDictionary
{
    struct Node
    {
        Node* children[26];
        char c;
        bool isKey;

        Node(char _)
            : c{ _ }
            , isKey{ false }
        {
            std::memset(children, 0, sizeof(this->children));
        }

    };

    Node* root;

public:
    WordDictionary()
        : root{ new Node{ '\0' } }
    {}

    ~WordDictionary()
    {
        delete root;
    }

    void addWord(const std::string& word)
    {
        Node* currentNode = root;
        for (char c : word)
        {
            int const index = c - 'a';
            Node*& child = currentNode->children[index];
            if (!child)
                child = new Node{ c };

            currentNode = child;
        }
        currentNode->isKey = true;
    }

    struct Searcher
    {
        Node* root;
        const std::string& word;
        Searcher(Node* root, const std::string& word)
            : root{ root }
            , word{ word }
        {}

        bool search()
        {
            return _recurse(0, root);
        }

        bool _recurse(int index, Node* node)
        {
            if (index == word.size())
                return node->isKey;

            if (word[index] == '.')
            {
                for (int i = 0; i < 26; ++i)
                {
                    if (Node* child = node->children[i])
                    {
                        bool const success = _recurse(index + 1, child);
                        if (success)
                            return true;
                    }
                }
                return false;
            }
            else
            {
                int const charIndex = word[index] - 'a';
                Node* child = node->children[charIndex];
                if (!child)
                    return false;

                return _recurse(index + 1, child);
            }
        }
    };

    bool search(const std::string& word)
    {
        Searcher s{ root, word };
        return s.search();
    }
};


int main(int argc, char* argv[])
{
    WordDictionary wordDictionary;
    wordDictionary.addWord("bad");
    wordDictionary.addWord("dad");
    wordDictionary.addWord("mad");
    std::cout << wordDictionary.search("pad") << std::endl; // return False
    std::cout << wordDictionary.search("bad") << std::endl; // return True
    std::cout << wordDictionary.search(".ad") << std::endl; // return True
    std::cout << wordDictionary.search("b..") << std::endl; // return True
    return 0;
}
