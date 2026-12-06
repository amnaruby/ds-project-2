#pragma once
#include "AlgorithmState.h"
#include <numeric>
#include <utility>
namespace GraphAlgorithms
{
struct UnionFind
{
    IDs parent, count;
    UnionFind(int n = 0) : parent(n), count(n, 1)
    {
        std::iota(parent.begin(), parent.end(), 0);
    }
    int root(int u)
    {
        if (parent[u] != u)
            parent[u] = root(parent[u]);
        return parent[u];
    }
    bool join(int a, int b)
    {
        a = root(a);
        b = root(b);
        if (a == b)
            return false;
        if (count[a] < count[b])
            std::swap(a, b);
        parent[b] = a;
        count[a] += count[b];
        return true;
    }
};
Result bfs(const Graph &, int source, bool trace = true);
Result dfs(const Graph &, int source, bool trace = true);
Result components(const Graph &, bool trace = true);
Result dijkstra(const Graph &, int source, bool trace = true);
Result bellmanFord(const Graph &, int source, bool trace = true);
Result kruskal(const Graph &, bool trace = true);
Result prim(const Graph &, int source, bool trace = true);
Result kahn(const Graph &, bool trace = true);
Result bipartite(const Graph &, bool trace = true);
Result critical(const Graph &, bool trace = true);
Result maxFlow(const Graph &, int source, int sink, bool trace = true);
} // namespace GraphAlgorithms
