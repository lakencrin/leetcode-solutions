#include <vector>
#include <algorithm>
#include <iostream>
#include <set>
#include <map>
#include <deque>
#include <queue>
#include <unordered_map>
#include <list>

class LRUCache {
    std::unordered_map<int, int> _cache;
    std::list<int> _order;

    int const _capacity;
    
public:
    LRUCache(int capacity)
        : _cache{}
        , _order{}
        , _capacity{ capacity }
    {
        _cache.reserve(capacity);    
    }
    
    int get(int key) {
        auto iter = _cache.find(key);
        if (iter == _cache.end())
            return -1;
        
        return iter->second;
    }
    
    void put(int key, int value) {
        auto iter = _cache.find(key);
        if (iter == _cache.end())
        {
            if (_cache.size() == _capacity)
            {
                _cache.erase(_order.front());
                _order.pop_front();
            }

            _order.push_back(key);
            _cache[key] = value;
        }
        else
        {
            iter->second = value;
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */

int main()
{
    LRUCache lRUCache(2);
    lRUCache.put(1, 1); // cache is {1=1}
    lRUCache.put(2, 2); // cache is {1=1, 2=2}
    std::cout << lRUCache.get(1) << std::endl;    // return 1
    lRUCache.put(3, 3); // LRU key was 2, evicts key 2, cache is {1=1, 3=3}
    std::cout << lRUCache.get(2) << std::endl;    // returns -1 (not found)
    lRUCache.put(4, 4); // LRU key was 1, evicts key 1, cache is {4=4, 3=3}
    std::cout << lRUCache.get(1) << std::endl;    // return -1 (not found)
    std::cout << lRUCache.get(3) << std::endl;    // return 3
    std::cout << lRUCache.get(4) << std::endl;    // return 4
    return 0;
}