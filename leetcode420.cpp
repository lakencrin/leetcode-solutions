#include <vector>
#include <iostream>
#include <queue>
#include <utility>
#include <algorithm>

std::ostream& operator<<(std::ostream& out, const std::vector<int>& v);

class Solution {
public:
    int strongPasswordChecker(std::string password) {
        int below = std::max(0, 6 - static_cast<int32_t>(password.size()));
        int over = std::max(0, static_cast<int32_t>(password.size()) - 20);


        bool hasUppercase = false;
        bool hasLowercase = false;
        bool hasDigit = false;

        std::priority_queue<int, std::vector<int>, std::greater<int>> q;
        
        char prev = '\0';
        int prevCount = 1;

        for (int i = 0; i < password.size(); ++i)
        {
            hasUppercase = hasUppercase || std::isupper(password[i]);
            hasLowercase = hasLowercase || std::islower(password[i]);
            hasDigit = hasDigit || std::isdigit(password[i]);

            if (password[i] == prev)
                ++prevCount;
            else
            {
                if (prevCount > 2)
                    q.push(prevCount);
                
                prev = password[i];
                prevCount = 1;
            }
        }
        if (prevCount > 2)
            q.push(prevCount);
        

        int insertCount = 0;
        int totalSteps = 0;

        std::priority_queue<int, std::vector<int>, std::greater<int>> q2;

        while (q.size())
        {
            int seq = q.top();
            q.pop();

            if (over && seq % 3 == 0)
            {
                q2.push(seq - 1);
                --over;
                ++totalSteps;
            }
            else
                q2.push(seq);
        }

        while (q2.size())
        {
            int seq = q2.top();
            q2.pop();

            if (over > 1 && seq % 3 == 1)
            {
                q.push(seq - 2);
                over -= 2;
                totalSteps += 2;
            }
            else
                q.push(seq);
        }

        //q.swap(q2);


        while ((over || below) && q.size())
        {
            int seq = q.top();

            if (over)
            {
                int deleteStepCount = seq - 2;
                if (over >= deleteStepCount)
                {
                    q.pop();
                    over -= deleteStepCount;
                    totalSteps += deleteStepCount;
                }
                else
                {
                    int newSeq = seq - over;
                    totalSteps += over;
                    over = 0;
                    q.pop();
                    if (newSeq > 2)
                        q.push(newSeq);
                }
            }
            else
            {
                int insertStepCount = (seq - 1) / 2;
                if (below >= insertStepCount)
                {
                    insertCount += insertStepCount;
                    below -= insertStepCount;
                    q.pop();
                }
                else
                {
                    int newSeq = seq - below * 2;
                    insertCount += below;
                    below = 0;
                    q.pop();
                    if (newSeq > 2)
                        q.push(newSeq);
                }
            }
        }
        
        if ((below || over))
        {
            if (below)
            {
                insertCount += below;
                below = 0;
            }
            else
            {
                totalSteps += over;
                over = 0;
            }
        }
        else
        {
            while (q.size())
            {
                int seq = q.top();
                insertCount += seq / 3;
                q.pop();
            }
        }

        totalSteps += std::max(insertCount, static_cast<int>(!hasLowercase) + static_cast<int>(!hasUppercase) + static_cast<int>(!hasDigit));
        return totalSteps;
    }
};

int main()
{
    Solution s;
    std::cout << s.strongPasswordChecker("a") << std::endl; // 5
    std::cout << s.strongPasswordChecker("1337C0d3") << std::endl; // 0
    std::cout << s.strongPasswordChecker("aA1") << std::endl; // 3
    std::cout << s.strongPasswordChecker("Baaabbbbb0") << std::endl; // 2
    std::cout << s.strongPasswordChecker("Baaabb0") << std::endl; // 1
    std::cout << s.strongPasswordChecker("Baaba0") << std::endl; // 0
    std::cout << s.strongPasswordChecker("aaa111") << std::endl; // 2
    std::cout << s.strongPasswordChecker("bbaaaaaaaaaaaaaaacccccc") << std::endl; //8
    std::cout << s.strongPasswordChecker("aaaaaaaAAAAAA6666bbbbaaaaaaABBC") << std::endl; // 13
    std::cout << s.strongPasswordChecker("aaaaAAAAAA000000123456") << std::endl; // 5


    return 0;
}

std::ostream& operator<<(std::ostream& out, const std::vector<int>& v)
{
    for (int i : v)
        out << i << ' ';
    return out;
}