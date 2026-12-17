#include <string>
#include <vector>
#include <iostream>
#include <queue>
#include <set>

class Trie
{
public:
    struct Node
    {
        Node* parent;
        Node* children[26];
        bool isKey = false;
        bool found = false;
        char c = '\0';

        Node()
        {
            parent = nullptr;
            std::memset(children, 0, sizeof(children));
        }

        inline bool hasChar(char c)
        {
            return hasIndex(c - 'a');
        }

        inline bool hasIndex(int index)
        {
            return children[index];
        }

        Node* charNode(char c)
        {
            return children[c - 'a'];
        }
    };

    Node* _root;

    Trie()
        : _root{ new Node }
    {}

    bool add(const std::string& value)
    {
        Node* currentNode = _root;
        for (int i = 0; i < value.size(); ++i)
        {
            char const currentChar = value[i];
            char const nodeIndex = currentChar - 'a';
            if (!currentNode->children[nodeIndex])
            {
                Node* const newNode = new Node;
                newNode->parent = currentNode;
                newNode->c = currentChar;
                currentNode->children[nodeIndex] = newNode;
            }

            currentNode = currentNode->children[nodeIndex];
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
            if (!currentNode->children[nodeIndex])
                return false;

            currentNode = currentNode->children[nodeIndex];
        }
        return currentNode->isKey;
    }
};

struct Searcher
{
    Trie* trie;
    const std::vector<std::vector<char>>& board;
    int const irow;
    int const icol;
    int const rowCount;
    int const colCount;
    uint8_t visited[13][13];
    std::vector<std::string> result;

    Searcher(Trie* trie, std::vector<std::vector<char>>& board, int row, int col)
        : trie{ trie }
        , board{ board }
        , irow{ row }
        , icol{ col }
        , rowCount{ static_cast<int>(board.size()) }
        , colCount{ static_cast<int>(board.front().size()) }
    {
    }

    std::vector<std::string> search()
    {
        Trie::Node* root = trie->_root;
        if (Trie::Node* child = root->charNode(board[irow][icol]))
        {
            int const row = irow;
            int const col = icol;

            if (child->isKey)
                _addToResult(child);

            if (row - 1 >= 0)
            {
                bfs(child, row - 1, col);
            }

            if (col + 1 < colCount)
            {
                bfs(child, row, col + 1);
            }

            if (row + 1 < rowCount)
            {
                bfs(child, row + 1, col);
            }

            if (col - 1 >= 0)
            {
                bfs(child, row, col - 1);
            }
        }
        return std::vector<std::string>{ result.begin(), result.end() };
    }

    void bfs(Trie::Node* node, int row, int col)
    {
        struct BFSInfo
        {
            Trie::Node* node;
            int row;
            int col;

            BFSInfo(Trie::Node* n, int r, int c)
                : node{ n }
                , row{ r }
                , col{ c }
            {}
        };

        std::queue<BFSInfo> q;
        q.emplace(node, row, col);

        uint8_t visited[13][13]{};
        visited[irow][icol] = 1;

        while (q.size())
        {
            BFSInfo& p = q.front();
            Trie::Node* node = p.node;
            row = p.row;
            col = p.col;

            //if (visited[row][col] == 0)
            {
                char const currentChar = board[row][col];

                if (Trie::Node* child = node->charNode(currentChar))
                {
                    visited[row][col] = 1;
                    if (child->isKey)
                    {
                        _addToResult(child);
                        child->found = true;
                    }

                    if (row - 1 >= 0)
                        q.emplace(child, row - 1, col);
                    if (row + 1 < rowCount)
                        q.emplace(child, row + 1, col);
                    if (col - 1 >= 0)
                        q.emplace(child, row, col - 1);
                    if (col + 1 < colCount)
                        q.emplace(child, row, col + 1);
                }
            }

            q.pop();
        }
    }

    void _addToResult(Trie::Node* node)
    {
        char buffer[11]{};
        int index = 10;
        while (node)
        {
            buffer[--index] = node->c;
            node = node->parent;
        }

        result.emplace_back(buffer + index + 1);
    }
};

class Solution {
public:
    std::vector<std::string> findWords(std::vector<std::vector<char>>& board, std::vector<std::string>& words) {
        Trie trie;
        for (std::string& word : words)
            trie.add(word);

        int const rowCount = board.size();
        int const colCount = board.front().size();
        std::set<std::string> result;

        for (int row = 0; row < rowCount; ++row)
        {
            for (int col = 0; col < colCount; ++col)
            {
                Searcher s{ &trie, board, row, col };
                std::vector<std::string> r = s.search();
                for (auto& s : r)
                    result.insert(s);
            }
        }
        return std::vector<std::string>{ result.begin(), result.end() };
    }
};



int main(int argc, char* argv[])
{
    //std::vector<std::vector<char>> input
    //{
    //    { 'x', 'e', 'r', 'm' },
    //    { 'a', 'o', 'k', 'x' },
    //    { 't', 'p', 'e', 'n' },
    //    { 'h', 'a', 'y', 'd' },
    //};
    //std::vector<std::string> words
    //{
    //    "oath",
    //    "open",
    //    "okey",
    //    "okay",
    //    "day",
    //    "rex",
    //    "xer",
    //    "xe",
    //    "xat",
    //    "xor",
    //    "pokeyah",
    //};

    std::vector<std::vector<char>> input
    {
        { 'a', 'b', 'c' },
        { 'a', 'e', 'd' },
        { 'a', 'f', 'g' },
    };
    std::vector<std::string> words
    {
        "abcdefg","gfedcbaaa","eaabcdgfa","befa","dgc","ade"
    };

    Solution s;
    auto result = s.findWords(input, words);
    for (auto& r : result)
    {
        std::cout << r << std::endl;
    }
    //int const rowCount = input.size();
    //int const colCount = input.front().size();

    //for (int i = 0; i < rowCount; ++i)
    //{
    //    for (int j = 0; j < colCount; ++j)
    //    {
    //        std::cout << "=====================\n";
    //        std::cout << i << '\t' << j << std::endl;

    //        bfs(input, i, j);

    //        std::cout << std::endl;
    //        std::cout << std::endl;
    //    }
    //}

    return 0;
}

std::ostream& operator<<(std::ostream& out, const std::pair<int, int>& p)
{
    return out << '(' << p.first << ", " << p.second << ')';
}

void bfs(const std::vector<std::vector<char>>& board, int row, int col)
{
    int const rowCount = board.size();
    int const colCount = board.front().size();

    uint8_t visited[13][13]{};
    std::queue<std::pair<int, int>> q;
    q.emplace(row, col);

    while (q.size())
    {
        std::pair<int, int>& p = q.front();
        row = p.first;
        col = p.second;

        if (!visited[row][col])
        {
            std::cout << p << std::endl;
            visited[row][col] = 1;

            if (row - 1 >= 0)
                q.emplace(row - 1, col);
            if (col - 1 >= 0)
                q.emplace(row, col - 1);
            if (row + 1 < rowCount)
                q.emplace(row + 1, col);
            if (col + 1 < colCount)
                q.emplace(row, col + 1);
        }

        q.pop();
    }
}