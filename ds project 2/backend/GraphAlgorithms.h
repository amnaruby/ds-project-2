#pragma once
#include "AlgorithmState.h"
namespace GraphAlgorithms
{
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
