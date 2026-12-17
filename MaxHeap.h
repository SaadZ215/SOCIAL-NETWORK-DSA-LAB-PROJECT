#ifndef MAXHEAP_H
#define MAXHEAP_H
class MaxHeap {
private:
    struct Suggestion {
        int userId;
        int mutualCount;
    };
    Suggestion* heap;
    int capacity, count;
    void swapItems(int a, int b);
    void grow();
public:
    MaxHeap(int size);
    ~MaxHeap();
    void clear();
    bool insert(int userId, int mutualCount);
    bool removeMax(int& userId, int& mutualCount);
    bool isEmpty() const;
};
#endif
