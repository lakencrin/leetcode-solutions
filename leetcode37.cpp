#include <vector>
#include <algorithm>
#include <iostream>
#include <set>
#include <map>
#include <deque>
#include <queue>


class Solution {
public:
    static inline uint8_t isdigit(char c)
    {
        if (c > '0' && c <= '9')
            return c - '0';
        return 0;
    }

    static inline char toDigit(uint8_t c)
    {
        return c + '0';
    }

    static inline uint8_t boxIndex(uint8_t r, uint8_t c)
    {
        return r * 3 + c;
    }


    static inline uint8_t toBoxIndex(uint8_t r, uint8_t c)
    {
        return boxIndex(r / 3, c / 3);
    }


    class SudokuPartInfo
    {
        //std::set<uint8_t> _contains;
        //std::set<uint8_t> _lacks;
        uint8_t presence[10]{};

    public:
        explicit SudokuPartInfo()
            //: _lacks{ defaultSet }
        {}

        inline void addDigit(uint8_t digit)
        {
            presence[digit] = 1;
            //_contains.insert(digit);
            //_lacks.erase(digit);
        }
        inline void removeDigit(uint8_t digit)
        {
            presence[digit] = 0;
            //_contains.erase(digit);
            //_lacks.insert(digit);
        }

        bool hasDigit(uint8_t digit) const noexcept
        {
            return !!presence[digit];
        }

        //inline const std::set<uint8_t>& contains() const noexcept
        //{
        //    return _contains;
        //}
        //inline const std::set<uint8_t>& lacks() const noexcept
        //{
        //    return _lacks;
        //}
    };

    using Board = std::vector<std::vector<char>>;

    class SudokuInfo
    {
        Board& _board;

        SudokuPartInfo rowsInfo[9];
        SudokuPartInfo colsInfo[9];
        SudokuPartInfo boxesInfo[9];

    public:
        SudokuInfo(Board& board)
            : _board{ board }
        {
            for (int i = 0; i < 9; ++i)
            {
                std::vector<char>& row = board[i];
                for (int j = 0; j < 9; ++j)
                    if (uint8_t digit = isdigit(row[j]))
                        addDigit(i, j, digit);
            }
        }

        void addDigit(int r, int c, int digit)
        {
            rowsInfo[r].addDigit(digit);
            colsInfo[c].addDigit(digit);

            int const boxIndex = Solution::toBoxIndex(r, c);
            boxesInfo[boxIndex].addDigit(digit);
        }

        void removeDigit(int r, int c, int digit)
        {
            rowsInfo[r].removeDigit(digit);
            colsInfo[c].removeDigit(digit);

            int const boxIndex = Solution::toBoxIndex(r, c);
            boxesInfo[boxIndex].removeDigit(digit);
        }

        bool valid(int r, int c, char val) const {
            for (int i = 0; i < 9; i++) {
                if (_board[r][i] == val || _board[i][c] == val) return false;
                if (_board[3 * (r / 3) + i / 3][3 * (c / 3) + i % 3] == val) return false;
            }
            return true;
        }

        //std::vector<uint8_t> possibleValues(int r, int c) const
        //{
        //    const std::set<uint8_t>& rowsSet = rowsInfo[r].lacks();
        //    const std::set<uint8_t>& colsSet = colsInfo[c].lacks();

        //    int const boxIndex = toBoxIndex(r, c);
        //    const std::set<uint8_t>& boxSet = boxesInfo[boxIndex].lacks();


        //    std::vector<uint8_t> temp;
        //    std::vector<uint8_t> res;
        //    std::set_intersection(rowsSet.begin(), rowsSet.end(), colsSet.begin(), colsSet.end(), std::back_inserter(temp));
        //    std::set_intersection(temp.begin(), temp.end(), boxSet.begin(), boxSet.end(), std::back_inserter(res));
        //    return res;
        //}

        //void possibleValues(int r, int c, std::vector<uint8_t>& output) const
        //{
        //    const std::set<uint8_t>& rowsSet = rowsInfo[r].lacks();
        //    const std::set<uint8_t>& colsSet = colsInfo[c].lacks();

        //    int const boxIndex = toBoxIndex(r, c);
        //    const std::set<uint8_t>& boxSet = boxesInfo[boxIndex].lacks();


        //    std::vector<uint8_t> temp;
        //    std::set_intersection(rowsSet.begin(), rowsSet.end(), colsSet.begin(), colsSet.end(), std::back_inserter(temp));
        //    std::set_intersection(temp.begin(), temp.end(), boxSet.begin(), boxSet.end(), std::back_inserter(output));
        //}

        bool isValuePossible(int r, int c, int digit) const
        {
            return !(rowsInfo[r].hasDigit(digit) || colsInfo[c].hasDigit(digit) || boxesInfo[toBoxIndex(r, c)].hasDigit(digit));
        }
    };

    bool backtrace(std::vector<std::vector<char>>& board, SudokuInfo& info, int r, int c)
    {
        int const nextRow = c == 8 ? r + 1 : r;
        int const nextCol = c == 8 ? 0 : c + 1;
        if (r == 9)
            return true;

        if (board[r][c] == '.')
        {
            //std::vector<uint8_t> possibleValues = info.possibleValues(r, c);
            //if (possibleValues.empty())
            //    return false;
            // std::vector<uint8_t> possibleValues;
            // info.possibleValues(r, c, possibleValues);
            
            //for (int value : possibleValues)
            for (int value = 1; value <= 9; ++value)
            {
                //if (!info.valid(r, c, toDigit(value)))
                //    continue;
                if (!info.isValuePossible(r, c, value))
                    continue;
                board[r][c] = toDigit(value);
                info.addDigit(r, c, value);

                if (!backtrace(board, info, nextRow, nextCol))
                {
                    board[r][c] = '.';
                    info.removeDigit(r, c, value);
                }
                else
                {
                    return true;
                }
            }
            return false;
        }

        return backtrace(board, info, nextRow, nextCol);
    }

    void solveSudoku(std::vector<std::vector<char>>& board) {

        SudokuInfo info{ board };
        backtrace(board, info, 0, 0);
    }
};

using namespace std;
class Solution2 {
private:
    bool valid(int r, int c, vector<vector<char>>& board, char val) {
        for (int i = 0; i < 9; i++) {
            if (board[r][i] == val || board[i][c] == val) return false;
            if (board[3 * (r / 3) + i / 3][3 * (c / 3) + i % 3] == val) return false;
        }
        return true;
    }

    bool solve(vector<vector<char>>& board) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                if (board[i][j] == '.') {
                    for (char val = '1'; val <= '9'; val++) {
                        if (valid(i, j, board, val)) {
                            board[i][j] = val;
                            if (solve(board)) return true;
                            board[i][j] = '.';
                        }
                    }
                    return false;
                }
            }
        }
        return true;
    }
public:
    void solveSudoku(vector<vector<char>>& board) {
        solve(board);
    }
};

int main()
{
    Solution s;
    std::vector<std::vector<char>> input
//        {
//
//   { '5','3','.','.','7','.','.','.','.' },
//   { '6','.','.','1','9','5','.','.','.' },
//   { '.','9','8','.','.','.','.','6','.' },
//   { '8','.','.','.','6','.','.','.','3' },
//   { '4','.','.','8','.','3','.','.','1' },
//   { '7','.','.','.','2','.','.','.','6' },
//   { '.','6','.','.','.','.','2','8','.' },
//   { '.','.','.','4','1','9','.','.','5' },
//   { '.','.','.','.','8','.','.','7','9' }
//};
    //{
    //    {'.','.','9','7','4','8','.','.','.'},
    //    {'7','.','.','.','.','.','.','.','.'},
    //    {'.','2','.','1','.','9','.','.','.'},
    //    {'.','.','7','.','.','.','2','4','.'},
    //    {'.','6','4','.','1','.','5','9','.'},
    //    {'.','9','8','.','.','.','3','.','.'},
    //    {'.','.','.','8','.','3','.','2','.'},
    //    {'.','.','.','.','.','.','.','.','6'},
    //    {'.','.','.','2','7','5','9','.','.'}
    //};
    {
{'.','.','.','.','.','.','.','.','.'},
{'.','9','.','.','1','.','.','3','.'},
{'.','.','6','.','2','.','7','.','.'},
{'.','.','.','3','.','4','.','.','.'},
{'2','1','.','.','.','.','.','9','8'},
{'.','.','.','.','.','.','.','.','.'},
{'.','.','2','5','.','6','4','.','.'},
{'.','8','.','.','.','.','.','1','.'},
{'.','.','.','.','.','.','.','.','.'}
   };
    int const k = 3;

    s.solveSudoku(input);
    
    for (auto& row : input)
    {
        for (auto field : row)
            std::cout << field << ' ';
        std::cout << std::endl;
    }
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