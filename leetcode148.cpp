#include <vector>
#include <algorithm>
#include <iostream>
#include <set>
#include <map>
#include <deque>
#include <queue>

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    static int listLength(ListNode* head)
    {
        int count = 0;
        while (head)
        {
            head = head->next;
            ++count;
        }
        return count;
    }

    static ListNode* findNodeByIndex(ListNode* head, int index)
    {
        while (--index)
            head = head->next;
        
        ListNode* result = head->next;
        head->next = nullptr;
        return result;
    }

    ListNode* sortList(ListNode* head) {
        int length = listLength(head);
        if (length <= 1)
            return head;

        return sortList(head, length);
    }

    ListNode* sortList(ListNode* head, int length)
    {
        if (length <= 1)
            return head;

        int const secondListIndex = length / 2;
        ListNode* const secondList = findNodeByIndex(head, secondListIndex);
        int const secondListLength = length - secondListIndex;
        ListNode* const sortedSecond = sortList(secondList, secondListLength);

        int firstListLength = length - secondListLength;
        ListNode* const sortedFirst = sortList(head, firstListLength);
        
        return mergeLists(sortedFirst, sortedSecond);
    }

    ListNode* mergeLists(ListNode* first, ListNode* second)
    {
        ListNode* newHead = nullptr;
        ListNode* current = nullptr;
        while (true)
        {
            if (first && second)
            {
                if (first->val < second->val)
                {
                    if (current)
                    {
                        current->next = first;
                        current = first;
                    }
                    else
                    {
                        current = first;
                        newHead = first;
                    }

                    first = first->next;
                }
                else
                {
                    if (current)
                    {
                        current->next = second;
                        current = second;
                    }
                    else
                    {
                        current = second;
                        newHead = second;
                    }
                    second = second->next;
                }
            }
            else if (first)
            {
                if (current)
                {
                    current->next = first;
                    current = first;
                }
                else
                {
                    current = first;
                    newHead = first;
                }
                first = first->next;
            }
            else if (second)
            {
                if (current)
                {
                    current->next = second;
                    current = second;
                }
                else
                {
                    current = second;
                    newHead = second;
                }
                second = second->next;                
            }
            else
                break;
        }
        return newHead;
    }
};

int main()
{
    Solution s;
    //std::vector<int> input{ 1,3,-1,-3,5,3,6,7 };
    std::vector<int> input{ 4,2,1,3 };
    std::vector<std::shared_ptr<ListNode>> nodes;
    std::shared_ptr<ListNode> previousNode;
    std::shared_ptr<ListNode> head;
    for (int i : input)
    {
        std::shared_ptr<ListNode> node = std::make_shared<ListNode>(i);
        if (previousNode)
            previousNode->next = node.get();

        if (!head)
            head = node;
        
        previousNode = node;
        nodes.push_back(node);
    }

    ListNode* newHead = s.sortList(head.get());

    while (newHead)
    {
        std::cout << newHead->val << ' ';
        newHead = newHead->next;
    }
    std::cout << std::endl;
    return 0;
}

// class Solution {
// public:
//     std::vector<int> maxSlidingWindow(std::vector<int>& nums, int k) {
//         int max = -100000;
//         auto left = nums.begin();
//         auto right = std::next(left, k);
//         using dpair = std::pair<int, int>;
//         std::deque<dpair> d;

//         int index = 0;
//         while (left < right)
//         {
//             int const value = *left;
//             if (d.empty())
//                 d.push_back(std::make_pair(value, index));
//             else
//             {
//                 while (!d.empty() && d.back().first <= value)
//                     d.pop_back();
//                 d.push_back(std::make_pair(value, index));
//             }

//             ++index;
//             std::advance(left, 1);
//         }

//         std::vector<int> result = std::vector<int>{ d.front().first };
//         result.reserve(nums.size() - k + 1);

//         while (right != nums.end())
//         {
//             if (d.front().second <= index - k)
//                 d.pop_front();

//             int const value = *right;
//             while (!d.empty() && d.back().first < value)
//                 d.pop_back();
//             d.push_back(std::make_pair(value, index));

//             ++right;
//             ++index;
//             result.push_back(d.front().first);
//         }
//         return result;
//     }
// };