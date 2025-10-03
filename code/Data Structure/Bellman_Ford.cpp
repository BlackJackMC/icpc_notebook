#include <bits/stdc++.h>

using namespace std;

class Bellman_Ford
{

    struct Edge
    {
        int source;
        int target;
        int weight;
    };

    int dist[MAX];
    vector<Edge> graph;

    void BellmanFord(int s)
    {
        fill(dist, dist + n + 1, INF);
        dist[s] = 0;
        for (int i = 0; i < n - 1; i++)
        {
            for (Edge edge : graph)
            {
                int u = edge.source;
                int v = edge.target;
                int w = edge.weight;
                if (dist[u] != INF and (dist[u] + w < dist[v]))
                {
                    dist[v] = dist[u] + w;
                }
            }
        }
    }
}