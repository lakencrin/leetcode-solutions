#include <algorithm>
#include <iostream>
#include <iomanip>
#include <functional>

template <class Data>
struct TreeNode
{
    TreeNode* parent;
    TreeNode* left;
    TreeNode* right;
    enum Color
    {
        Black = 0,
        Red = 1,
    } color;
    Data data;

    TreeNode(Data&& _data, Color _color = Color::Red)
        : data{ _data }
        , color{ _color }
        , parent{ nullptr }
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

    void erase(Value value)
    {
        if (!_root)
            return;
        Node* node = find(value);
        if (!node)
            return;

        Node* parent = node->parent;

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
        --_count;
    }

    void insert(Value value)
    {
        if (!_root)
        {
            _root = new Node{ std::move(value), Node::Black };
        }
        else
        {
            Node* gNode = nullptr;
            Node* parent = _root;
            Node* newNode = new Node{ std::move(value) };
            Comparator comparator;

            bool gLeft = false;
            bool pLeft = false;

            while (true)
            {
                if (parent->color == Node::Black)
                {
                    if (parent->left && parent->left->color == Node::Red && parent->right && parent->right->color == Node::Red)
                    {
                        if (parent != _root)
                            parent->color = Node::Red;
                        parent->left->color = Node::Black;
                        parent->right->color = Node::Black;

                        if (gNode && gNode->color == Node::Red)
                            _onTwoConsecutiveRedNodes(parent, gNode, gLeft, pLeft);
                    }
                }

                if (comparator(value, parent->data))
                {
                    gLeft = pLeft;
                    pLeft = true;
                    if (parent->left)
                    {
                        gNode = parent;
                        parent = parent->left;
                    }
                    else
                    {
                        newNode->parent = parent;
                        parent->left = newNode;

                        break;
                    }
                }
                else if (comparator(parent->data, value))
                {
                    gLeft = pLeft;
                    pLeft = false;
                    if (parent->right)
                    {
                        gNode = parent;
                        parent = parent->right;
                    }
                    else
                    {
                        newNode->parent = parent;
                        parent->right = newNode;
                        break;
                    }
                }
                else
                    return;
            }

            if (parent->color == Node::Red)
                _onTwoConsecutiveRedNodes(newNode, parent, gLeft, pLeft);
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

    void _rotateRight(Node* node)
    {
        if (!node)
            return;

        Node* parent = node->parent;
        Node* newNode = node->left;
        if (!newNode)
            return;

        node->left = newNode->right;
        if (newNode->right)
            newNode->right->parent = node;

        newNode->right = node;
        node->parent = newNode;
        newNode->parent = parent;

        if (!parent)
            _root = newNode;
        else if (parent->left == node)
            parent->left = newNode;
        else if (parent->right == node)
            parent->right = newNode;
    }

    void _rotateLeft(Node* node)
    {
        Node* parent = node->parent;
        Node* newNode = node->right;
        if (!newNode)
            return;

        node->right = newNode->left;
        if (newNode->left)
            newNode->left->parent = node;

        newNode->left = node;
        node->parent = newNode;
        newNode->parent = parent;

        if (!parent)
            _root = newNode;
        else if (parent->left == node)
            parent->left = newNode;
        else if (parent->right == node)
            parent->right = newNode;
    }

    void _onTwoConsecutiveRedNodes(Node* lower, Node* upper, bool gLeft, bool pLeft)
    {
        if (gLeft == pLeft)
        {
            if (upper->parent)
            {
                lower->color = lower->color == Node::Black ? Node::Red : Node::Black;
                upper->color = upper->color == Node::Black ? Node::Red : Node::Black;
                if (gLeft == true)
                    _rotateRight(upper->parent);
                else
                    _rotateLeft(upper->parent);
            }
        }        else if (upper->parent)
        {
            if (pLeft == false)
            {
                lower->color = lower->color == Node::Black ? Node::Red : Node::Black;
                upper->parent->color = upper->parent->color == Node::Black ? Node::Red : Node::Black;

                if (pLeft == true)
                {
                    _rotateRight(upper);
                    _rotateLeft(upper->parent);
                }
                else
                {
                    _rotateLeft(upper);
                    _rotateRight(upper->parent);

                }
            }

        }
    }

};


int main(int argc, char* argv[])
{
    Tree tree;

    //int input[] = { 15, 34, 19, 60, 96, 2, 7, 38, 79, 93, 94, 25 };
    int input[] = { 50, 25, 75, 12, 37, 6, 18, 3 };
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

    //tree.erase(79);
    //tree.erase(2);
    //tree.erase(15);

    auto callback = [](const int& data)
    {
        std::cout << data << std::endl;
    };

    tree.visit(callback);

    return 0;
}