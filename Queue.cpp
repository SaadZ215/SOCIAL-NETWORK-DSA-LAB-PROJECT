#include "Queue.h"
Queue::Queue(int size) {
    capacity = size + 1;
    items = new int[capacity];
    frontIndex = rearIndex = count = 0;
}
Queue::~Queue() { delete[] items; }
void Queue::grow() {
    int newCapacity = capacity * 2;
    int* newItems = new int[newCapacity];
    for (int i = 0; i < count; i++)
        newItems[i] = items[(frontIndex + i) % capacity];
    delete[] items;
    items = newItems;
    capacity = newCapacity;
    frontIndex = 0;
    rearIndex = count;
}
bool Queue::enqueue(int value) {
    if (count == capacity - 1) grow();
    items[rearIndex] = value;
    rearIndex = (rearIndex + 1) % capacity;
    count++;
    return true;
}
bool Queue::dequeue(int& value) {
    if (count == 0) return false;
    value = items[frontIndex];
    frontIndex = (frontIndex + 1) % capacity;
    count--;
    return true;
}
bool Queue::isEmpty() const { return count == 0; }
void Queue::clear() { frontIndex = rearIndex = count = 0; }
