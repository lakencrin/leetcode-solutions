#include <vector>
#include <iostream>

template <class Data>
class TTreeNode
{

public:
	TTreeNode(const Data& data)
		: _data{ data }
		, left{ nullptr }
		, right{ nullptr }
	{ }

    Data _data;
    TTreeNode* left;
	TTreeNode* right;
};

template <>
class TTreeNode<void>
{
public:
	TTreeNode* left;
	TTreeNode* right;

	TTreeNode()
		: left{ nullptr }
		, right{ nullptr }
	{}
};

using TreeNode = TTreeNode<int>;

class Solution {
public:
    inline TreeNode* exists(TreeNode* root, int nodeAddr, int level)
    {
        TreeNode* node = root;
        int mask = 1 << (level - 1);
        while (node && mask)
        {
            if (nodeAddr & mask)
                node = node->right;
            else
                node = node->left;

            mask >>= 1;
        }
        return node;
    }

    int countNodes(TreeNode* root) {
        if (!root)
            return 0;

        int level = 0;
        TreeNode* node = root;
        while (node)
        {
            node = node->right;
            ++level;
        }

        int left = 1 << level;
        int right = 1 << (level + 1);

        while (true)
        {
            if (right - left <= 1)
                break;
            int mid = (right + left) / 2;
            if (exists(root, mid, level))
                left = mid;
            else
                right = mid;
        }

        return exists(root, left, level) ? left : left - 1;
    }
};

int main(int argc, char* argv[])
{
	int constexpr nodeCount = 1000;
    //int constexpr maxLevel = 3;
    TreeNode* root = new TreeNode{ 1 };

    std::vector<TreeNode*> nodes;
    nodes.reserve(nodeCount);
    nodes.push_back(root);

    for (int i = 1; i < nodeCount; ++i)
    {
        TreeNode* node = new TreeNode(i + 1);
		nodes.push_back(node);

		int const parentIndex = (i - 1) / 2;
		if (i % 2 == 0)
			nodes[parentIndex]->right = node;
		else
			nodes[parentIndex]->left = node;
	}

    Solution s;

    //int const min = 1 << maxLevel;
    //int const max = 1 << (maxLevel + 1);

    //for (int i = min; i < max; ++i)
    //{
    //    TreeNode* node = s.exists(root, i, maxLevel);
    //    if (node)
    //        std::cout << i << '\t' << std::boolalpha << node->_data << std::endl;
    //    else
    //        std::cout << i << '\t' << std::boolalpha << false << std::endl;
    //}

    std::cout << s.countNodes(root) << std::endl;

    for (auto node : nodes)
        delete node;

	return 0;
}