#include "../tests/Test.h"
#include <chrono>
using namespace std;
void benchmark()
{
    ofstream out("benchmarks/Results.txt");
    out << "Mean microseconds per run, 50 runs, trace off, chain plus i to i+2, unit weights and capacities\n";
    volatile long long checksum = 0;
    for (int n : {20, 100, 500})
    {
        Graph g(n), d(n, true);
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n && j <= i + 2; j++)
            {
                g.addEdge(i, j);
                d.addEdge(i, j, 1, 1);
            }
        out << "V=" << n << " E=" << g.edges().size() << "\n";
        auto timeRun = [&](const char *name, auto run) {
            auto start = chrono::steady_clock::now();
            for (int i = 0; i < 50; i++)
            {
                auto r = run();
                checksum += r.total + r.order.size() + r.distance.size() + r.color.size() + r.low.size();
            }
            out << name << " " << chrono::duration<double, micro>(chrono::steady_clock::now() - start).count() / 50
                << "\n";
        };
        timeRun("bfs", [&] { return bfs(g, 0, false); });
        timeRun("dfs", [&] { return dfs(g, 0, false); });
        timeRun("components", [&] { return components(g, false); });
        timeRun("dijkstra", [&] { return dijkstra(d, 0, false); });
        timeRun("bellmanFord", [&] { return bellmanFord(d, 0, false); });
        timeRun("prim", [&] { return prim(g, 0, false); });
        timeRun("kruskal", [&] { return kruskal(g, false); });
        timeRun("kahn", [&] { return kahn(d, false); });
        timeRun("bipartite", [&] { return bipartite(g, false); });
        timeRun("critical", [&] { return critical(g, false); });
        timeRun("maxFlow", [&] { return maxFlow(d, 0, n - 1, false); });
    }
}
