#ifndef QUEUE_H
#define QUEUE_H
class Queue {
private:
    int* items;
    int capacity, frontIndex, rearIndex, count;
public:
    Queue(int size);
    ~Queue();
    void grow();
    bool enqueue(int value);
    bool dequeue(int& value);
    bool isEmpty() const;
    void clear();
};
#endif
