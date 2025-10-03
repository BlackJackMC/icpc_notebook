#include <bits/stdc++.h>

using namespace std;

template <typename T>
using graph = vector<vector<T>>;

template <typename T>
class dfs_tree
{
private:
    vector<T> num, low, tail;
    long long t;
    void dfs(T u, graph<T> &G, T parent = -1)
    {
        num[u] = low[u] = ++t;
        for (const int v : G[u])
        {
            if (v == parent)
                continue;
            if (num[v] == 0)
            {
                dfs(v, G, u);
                low[u] = min(low[u], low[v]);
                child[u]++;
                if (low[v] > num[u])
                    bridge.push_back(make_pair(u, v));
                if (parent == -1)
                {
                    if (child[u] >= 2)
                        joint[u] = 1;
                }
                else if (low[v] >= num[u])
                    joint[u] = 1;
            }
            else
                low[u] = min(low[u], num[v]);
        }
        tail[u] = t;
    }

public:
    vector<T> joint, child;
    vector<pair<T, T>> bridge;
    T joint_count, bridge_count;
    void build(graph<T> &G)
    {
        num.assign(G.size(), 0);
        low.assign(G.size(), 0);
        tail.assign(G.size(), 0);
        joint.assign(G.size(), 0);
        child.assign(G.size(), 0);
        bridge.clear();

        joint_count = bridge_count = 0;
        t = 0;

        for (int i = 0; i < G.size(); i++)
            if (num[i] == 0)
                dfs(i, G);

        bridge_count = bridge.size();

        for (const T i : joint)
            joint_count += i;
    }
};