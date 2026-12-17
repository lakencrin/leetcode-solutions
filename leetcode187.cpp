#include <vector>
#include <algorithm>
#include <iostream>
#include <set>
#include <map>

class Solution {
public:
    std::vector<std::string> findRepeatedDnaSequences(std::string s) {
        auto left = s.begin();
        if (s.size() < 11)
            return {};
        
        int currentString = 0;
        uint8_t charMap[85]{};
        charMap[static_cast<uint8_t>(0b00)] = 'A'; 
        charMap[static_cast<uint8_t>(0b01)] = 'C'; 
        charMap[static_cast<uint8_t>(0b10)] = 'G'; 
        charMap[static_cast<uint8_t>(0b11)] = 'T'; 
        charMap[static_cast<uint8_t>('A')] = 0b00; 
        charMap[static_cast<uint8_t>('C')] = 0b01; 
        charMap[static_cast<uint8_t>('G')] = 0b10; 
        charMap[static_cast<uint8_t>('T')] = 0b11;

        auto const start = std::next(left, 10);
        while (left < start)
        {
            uint8_t const c = static_cast<uint8_t>(*left);
            currentString <<= 2;
            currentString |= charMap[c];
            ++left;
        }

        auto const stringEnd = s.end();
        std::map<int, int> hashMap{ { currentString, 1 } };
        //std::set<int> seen{ currentString };
        //std::set<int> res;
        while (left < stringEnd)
        {
            uint8_t const c = static_cast<uint8_t>(*left);

            currentString &= 0x0003ffff;
            currentString <<= 2;
            currentString |= charMap[c];
            hashMap[currentString] += 1;
            //if (seen.count(currentString))
            //    res.insert(currentString);
            //else
            //    seen.insert(currentString);
            ++left;
        }

        //result.reserve(res.size());

        char resString[11];
        resString[10] = 0;
        std::vector<std::string> result;

        for (auto& pair : hashMap)
        {
            if (pair.second < 2)
                continue;

            int str = pair.first;
            for (int i = 9; i >= 0; --i)
            {
                uint8_t const value = str & 0b11;
                resString[i] = charMap[value];
                str >>= 2;
            }
            result.emplace_back(resString);
        }

        return result;
    }
};

int main()
{
    Solution s;
    std::string input{ "AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT" };
    std::vector<std::string> result = s.findRepeatedDnaSequences(input);
    for (auto& res : result)
    {
        std::cout << res << ' ';
    }
    std::cout << std::endl;
    return 0;
}