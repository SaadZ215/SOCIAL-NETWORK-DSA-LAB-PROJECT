#ifndef DISJOINTSET_H
#define DISJOINTSET_H
class DisjointSet {
private:
    int* parent;
    int* rankValue;
    int size;
public:
    DisjointSet(int n = 1);
    ~DisjointSet();
    void reset(int n);
    int find(int x);
    void unite(int a, int b);
};
#endif
