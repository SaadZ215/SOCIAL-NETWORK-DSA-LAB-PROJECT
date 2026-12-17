#include "DisjointSet.h"
DisjointSet::DisjointSet(int n) {
    size = n;
    parent = new int[size];
    rankValue = new int[size];
    reset(n);
}
DisjointSet::~DisjointSet() { delete[] parent; delete[] rankValue; }
void DisjointSet::reset(int n) {
    if (n != size) {
        delete[] parent; delete[] rankValue;
        size = n;
        parent = new int[size];
        rankValue = new int[size];
    }
    for (int i = 0; i < size; i++) { parent[i] = i; rankValue[i] = 0; }
}
int DisjointSet::find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}
void DisjointSet::unite(int a, int b) {
    int rootA = find(a), rootB = find(b);
    if (rootA == rootB) return;
    if (rankValue[rootA] < rankValue[rootB]) parent[rootA] = rootB;
    else if (rankValue[rootA] > rankValue[rootB]) parent[rootB] = rootA;
    else { parent[rootB] = rootA; rankValue[rootA]++; }
}
