#include <algorithm>
#include <iostream>
#include <iomanip>
#include <functional>

template <class Data>
struct TreeNode
{
    TreeNode* left;
    TreeNode* right;
    Data data;

    TreeNode(Data&& _data)
        : data{ _data }
        , left{ nullptr }
        , right{ nullptr }
    {}
};

class Tree
{
public:
    using Value = int;
    using Node = TreeNode<Value>;
    using Comparator = std::less<Value>;

    Tree()
        : _root{ nullptr }
        , _count{ 0 }
    {}

    ~Tree()
    {
        delete _root;
    }

    Node* find(Value value)
    {
        Comparator cmp;

        Node* node = _root;
        while (node)
        {
            if (cmp(value, node->data))
                node = node->left;
            else if (cmp(node->data, value))
                node = node->right;
            else
                return node;
        }
        return nullptr;
    }

    std::pair<Node*, Node*> findWithParent(Value value)
    {
        Comparator cmp;

        Node* node = _root;
        Node* parent = nullptr;
        while (node)
        {
            if (cmp(value, node->data))
            {
                parent = node;
                node = node->left;
            }
            else if (cmp(node->data, value))
            {
                parent = node;
                node = node->right;
            }
            else
                return { node, parent };
        }
        return {};
    }

    void erase(Value value)
    {
        if (!_root)
            return;

        auto [node, parent] = findWithParent(value);
        if (!node)
            return;

        if (!node->left && !node->right)
        {
            if (parent)
            {
                if (parent->left == node)
                    parent->left = nullptr;
                else
                    parent->right = nullptr;
            }
            else
                _root = nullptr;
        }
        else if (!!node->left != !!node->right)
        {
            Node* newNode = node->left ? node->left : node->right;
            if (!parent)
            {
                _root = newNode;
            }
            else
            {
                Node*& newNodeRef = parent->left == node ? parent->left : parent->right;
                newNodeRef = newNode;
            }
        }
        else
        {
            Node* replacerParent = node;
            Node* replacer = node->right;
            while (replacer->left)
            {
                replacerParent = replacer;
                replacer = replacer->left;
            }

            if (!parent)
            {
                if (replacerParent == node)
                {
                    replacer->left = node->left;
                    _root = replacer;
                }
                else
                {
                    replacerParent->left = replacer->right;
                    replacer->right = node->right;
                    replacer->left = node->left;

                    _root = replacer;
                }
            }
            else
            {
                Node*& newNodeRef = parent->left == node ? parent->left : parent->right;
                if (replacerParent == node)
                {
                    replacer->left = node->left;
                    newNodeRef = replacer;
                }
                else
                {
                    replacerParent->left = replacer->right;
                    replacer->right = node->right;
                    replacer->left = node->left;
                    newNodeRef = replacer;
                }
            }
        }

        delete node;
    }

    void insert(Value value)
    {
        Node* newNode = new Node(std::move(value));
        if (!_root)
            _root = newNode;
        else
        {
            Node* parent = _root;

            while (true)
            {
                if (std::less<void>{}(value, parent->data))
                {
                    if (parent->left)
                    {
                        parent = parent->left;
                    }
                    else
                    {
                        parent->left = newNode;
                        break;
                    }
                }
                else
                {
                    if (parent->right)
                    {
                        parent = parent->right;
                    }
                    else
                    {
                        parent->right = newNode;
                        break;
                    }
                }
            }
        }

        ++_count;
    }

    int count() const noexcept
    {
        return _count;
    }

    void visit(std::function<void(int)> callback)
    {
        return _internalVisit(_root, callback);
    }

private:
    Node* _root;
    int _count;

    void _internalVisit(Node* node, std::function<void(const Value)>& callback)
    {
        if (!node)
            return;

        _internalVisit(node->left, callback);
        callback(node->data);
        _internalVisit(node->right, callback);
    }

};


int main(int argc, char* argv[])
{
    Tree tree;

    int input[] = { 15, 34, 19, 60, 96, 2, 7, 38, 79, 93, 94, 25 };
    for (int i : input)
    {
        tree.insert(i);
    }

    std::srand(std::time(nullptr));

    for (int i = 0; i < 20; ++i)
    {
        int rand = std::rand() % 100;
        std::cout << rand << ' ' << std::boolalpha << !!tree.find(rand) << '\n';
    }

    tree.erase(79);
    tree.erase(2);
    tree.erase(15);

    auto callback = [](const int& data)
    {
        std::cout << data << std::endl;
    };

    tree.visit(callback);

    return 0;
}