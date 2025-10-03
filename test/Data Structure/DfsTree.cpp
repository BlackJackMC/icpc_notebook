#include <bits/stdc++.h>
#include "../../code/Data Structure/DfsTree.cpp"

using namespace std;

graph<int> G;
dfs_tree<int> tree;

int main()
{
    int n, m;
    cin >> n >> m;

    G.resize(n + 1);

    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }

    tree.build(G);

    cout << tree.joint_count << " " << tree.bridge_count;
}