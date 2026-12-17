#include <string>
#include <iostream>

class Trie
{
    struct Node
    {
        Node* children[26];
        bool isKey = false;

        Node()
            : children{}
        {}

        ~Node()
        {
            for (Node* child : children)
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

    bool add(const std::string& value)
    {
        Node* currentNode = _root;
        for (int i = 0; i < value.size(); ++i)
        {
            char const currentChar = value[i];
            char const nodeIndex = currentChar - 'a';
            Node*& child = currentNode->children[nodeIndex];
            if (!child)
                child = new Node;

            currentNode = child;
        }
        
        if (currentNode->isKey)
            return false;

        currentNode->isKey = true;
        return true;
    }

    bool contains(const std::string& value)
    {
        Node* currentNode = _root;
        for (int i = 0; i < value.size(); ++i)
        {
            char const currentChar = value[i];
            char const nodeIndex = currentChar - 'a';
            Node* child = currentNode->children[nodeIndex];
            if (!child)
                return false;

            currentNode = child;
        }
        return currentNode->isKey;
    }
};

int main(int argc, char* argv[])
{
    Trie trie;
    trie.add("xer");
    trie.add("mocha");
    trie.add("xermocha");
    trie.add("xui");

    std::cout << std::boolalpha << trie.contains("xer") << std::endl;
    std::cout << std::boolalpha << trie.contains("xui") << std::endl;
    std::cout << std::boolalpha << trie.contains("pizda") << std::endl;
    std::cout << std::boolalpha << trie.contains("xermocha") << std::endl;
    std::cout << std::boolalpha << trie.contains("xermo") << std::endl;

    return 0;
}
