#include "MaxHeap.h"
MaxHeap::MaxHeap(int size) {
    capacity = size > 0 ? size : 1;
    heap = new Suggestion[capacity];
    count = 0;
}
MaxHeap::~MaxHeap() { delete[] heap; }
void MaxHeap::swapItems(int a, int b) {
    Suggestion temp = heap[a]; heap[a] = heap[b]; heap[b] = temp;
}
void MaxHeap::clear() { count = 0; }
void MaxHeap::grow() {
    int newCapacity = capacity * 2;
    Suggestion* newHeap = new Suggestion[newCapacity];
    for (int i = 0; i < count; i++) newHeap[i] = heap[i];
    delete[] heap;
    heap = newHeap;
    capacity = newCapacity;
}
bool MaxHeap::insert(int userId, int mutualCount) {
    if (count == capacity) grow();
    int i = count++;
    heap[i].userId = userId;
    heap[i].mutualCount = mutualCount;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[parent].mutualCount >= heap[i].mutualCount) break;
        swapItems(parent, i);
        i = parent;
    }
    return true;
}
bool MaxHeap::removeMax(int& userId, int& mutualCount) {
    if (count == 0) return false;
    userId = heap[0].userId;
    mutualCount = heap[0].mutualCount;
    heap[0] = heap[count - 1];
    count--;
    int i = 0;
    while (true) {
        int left = 2 * i + 1, right = 2 * i + 2, largest = i;
        if (left < count && heap[left].mutualCount > heap[largest].mutualCount) largest = left;
        if (right < count && heap[right].mutualCount > heap[largest].mutualCount) largest = right;
        if (largest == i) break;
        swapItems(i, largest); i = largest;
    }
    return true;
}
bool MaxHeap::isEmpty() const { return count == 0; }
