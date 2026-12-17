#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <string>
using namespace std;

class HashTable {
private:
    struct Slot {
        string key;
        int value;
        int state; // 0 empty, 1 used, 2 deleted
    };
    Slot* table;
    int capacity, usedCount;
    int hashKey(string key) const;
    void grow();
public:
    HashTable(int size = 4001);
    ~HashTable();
    bool insert(string key, int value);
    bool search(string key, int& value) const;
    bool remove(string key);
    void clear();
};
#endif
