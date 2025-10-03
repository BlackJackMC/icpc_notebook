#include <bits/stdc++.h>
using namespace std;

class dsu
{
private:
public:
    vector<int> parent, sz;
    int __n; // set count
    dsu(size_t n, int start_index = 1, int step = 1)
    {
        sz.resize(n, 1);
        parent.resize(n);
        __n = n;
        for (int i = start_index; i < start_index + n - 1; i += step)
            parent[i] = i;
    }
    int find(int node)
    {
        if (node == parent[node])
            return node;
        return parent[node] = find(parent[node]);
    }
    void merge(int a, int b)
    {
        int u = find(a), v = find(b);
        if (u == v)
            return;
        if (sz[u] < sz[v])
            swap(u, v);
        sz[u] += sz[v];
        parent[v] = u;
        __n--;
    }
    size_t size() const
    {
        return __n;
    }
};