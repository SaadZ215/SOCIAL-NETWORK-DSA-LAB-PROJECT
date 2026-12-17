#include "HashTable.h"

HashTable::HashTable(int size) {
    capacity = size > 0 ? size : 11;
    usedCount = 0;
    table = new Slot[capacity];
    for (int i = 0; i < capacity; i++) {
        table[i].state = 0;
        table[i].value = -1;
    }
}
HashTable::~HashTable() { delete[] table; }

int HashTable::hashKey(string key) const {
    unsigned long h = 0;
    for (int i = 0; i < (int)key.length(); i++)
        h = (h * 31 + key[i]) % capacity;
    return (int)h;
}

void HashTable::grow() {
    Slot* oldTable = table;
    int oldCapacity = capacity;
    capacity = capacity * 2 + 1;
    table = new Slot[capacity];
    usedCount = 0;
    for (int i = 0; i < capacity; i++) {
        table[i].state = 0;
        table[i].value = -1;
    }
    for (int i = 0; i < oldCapacity; i++) {
        if (oldTable[i].state == 1) insert(oldTable[i].key, oldTable[i].value);
    }
    delete[] oldTable;
}

bool HashTable::insert(string key, int value) {
    int start = hashKey(key), firstDeleted = -1;
    for (int step = 0; step < capacity; step++) {
        int pos = (start + step) % capacity;
        if (table[pos].state == 1 && table[pos].key == key) {
            table[pos].value = value;
            return true;
        }
        if (table[pos].state == 2 && firstDeleted == -1) firstDeleted = pos;
        if (table[pos].state == 0) {
            if ((usedCount + 1) * 10 >= capacity * 7) { grow(); return insert(key, value); }
            if (firstDeleted != -1) pos = firstDeleted;
            table[pos].key = key;
            table[pos].value = value;
            table[pos].state = 1;
            usedCount++;
            return true;
        }
    }
    if (firstDeleted != -1) {
        table[firstDeleted].key = key;
        table[firstDeleted].value = value;
        table[firstDeleted].state = 1;
        usedCount++;
        return true;
    }
    return false;
}

bool HashTable::search(string key, int& value) const {
    int start = hashKey(key);
    for (int step = 0; step < capacity; step++) {
        int pos = (start + step) % capacity;
        if (table[pos].state == 0) return false;
        if (table[pos].state == 1 && table[pos].key == key) {
            value = table[pos].value;
            return true;
        }
    }
    return false;
}

bool HashTable::remove(string key) {
    int start = hashKey(key);
    for (int step = 0; step < capacity; step++) {
        int pos = (start + step) % capacity;
        if (table[pos].state == 0) return false;
        if (table[pos].state == 1 && table[pos].key == key) {
            table[pos].state = 2;
            table[pos].value = -1;
            usedCount--;
            return true;
        }
    }
    return false;
}

void HashTable::clear() {
    for (int i = 0; i < capacity; i++) {
        table[i].state = 0;
        table[i].value = -1;
        table[i].key = "";
    }
    usedCount = 0;
}
