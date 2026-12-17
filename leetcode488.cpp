#include <vector>
#include <string>
#include <iostream>
#include <queue>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

// leetcode 488. Zuma Game
using BoardHand = std::pair<std::string, std::string>;
struct MyHash
{
    std::size_t operator()(const BoardHand& s) const noexcept
    {
        std::size_t h1 = std::hash<std::string>{}(s.first);
        std::size_t h2 = std::hash<std::string>{}(s.second);
        return h1 ^ (h2 << 1); // or use boost::hash_combine
    }
};

class Solution {
public:

    static std::unordered_map<BoardHand, int, MyHash> dp;
    
    int findMinStep(std::string board, std::string hand)
    {
        std::sort(hand.begin(), hand.end());
        return recurse(board, hand);
    }

    int recurse(const std::string& board, const std::string& hand)
    {
        if (board.size() == 0)
            return 0;
        if (hand.size() == 0)
            return -1;

        BoardHand pair{ board, hand };
        if (auto iter = dp.find(pair); iter != dp.end())
            return iter->second;

        int min = 100;
        for (int handIndex = 0; handIndex < hand.size(); ++handIndex)
        {
            if (handIndex != hand.size() - 1)
            {
                if (hand[handIndex] == hand[handIndex + 1])
                    continue;
            }

            char curBall = hand[handIndex];

            std::string handCopy = hand;
            handCopy.erase(handIndex, 1);

            for (int boardIndex = 0; boardIndex < board.size(); ++boardIndex)
            {
                if (boardIndex > 0 && (board[boardIndex - 1] == board[boardIndex]) && (board[boardIndex] != curBall))
                {
                    std::string boardCopy = board;
                    boardCopy.insert(boardCopy.begin() + boardIndex, curBall);
                    squashBalls(boardCopy);

                    int nextStep = recurse(boardCopy, handCopy);
                    if (nextStep != -1)
                        min = std::min(min, 1 + nextStep);
                }
                else if (curBall == board[boardIndex] && (boardIndex == 0 || board[boardIndex - 1] != curBall))
                {
                    std::string boardCopy = board;
                    boardCopy.insert(boardCopy.begin() + boardIndex, curBall);
                    squashBalls(boardCopy);

                    int nextStep = recurse(boardCopy, handCopy);
                    if (nextStep != -1)
                        min = std::min(min, 1 + nextStep);
                }
            }
        }

        if (min == 100)
            min = -1;

        dp[pair] = min;
        return min;
    }

    void squashBalls(std::string& board)
    {
        while (true)
        {
            char prev = board[0];
            int counter = 1;
            bool flag = false;

            for (int bi = 1; bi < board.size(); ++bi)
            {
                if (board[bi] == prev)
                {
                    ++counter;
                }
                else
                {
                    prev = board[bi];
                    if (counter > 2)
                    {
                        flag = true;
                        board.erase(bi - counter, counter);
                    }

                    counter = 1;

                    if (flag)
                        break;
                }
            }

            if (counter > 2)
                board.erase(board.size() - counter, counter);

            if (!flag)
                break;
        }
    }
};
std::unordered_map<BoardHand, int, MyHash> Solution::dp{};

int main(int argc, char* argv[])
{
    std::cout << Solution{}.findMinStep("WRRBBW", "RB") << std::endl;
    std::cout << Solution{}.findMinStep("WWRRBBWW", "WRBRW") << std::endl;
    //std::cout << Solution{}.findMinStep("WWBBWW", "WRBRW") << std::endl;
    //std::cout << Solution{}.findMinStep("RRBBWW", "RBRW") << std::endl;
    //std::cout << Solution{}.findMinStep("BBWW", "BRW") << std::endl;
    //std::cout << Solution{}.findMinStep("WW", "RW") << std::endl;
    std::cout << Solution{}.findMinStep("G", "GGGGG") << std::endl;
    std::cout << Solution{}.findMinStep("RRYYRRYRYRR", "RRRRR") << std::endl;
    return 0;
}
