#include "Test.h"
using namespace std;
ofstream report, record;
int failures = 0, checks = 0;
void check(bool ok, const char *input, const char *expected)
{
    checks++;
    report << input << " | " << expected << " | " << (ok ? "PASS" : "FAIL") << "\n";
    if (!ok)
    {
        failures++;
        cerr << "Failed " << input << endl;
    }
}
void evidence(int mission, const char *name, const Result &r, bool ok)
{
    auto g = referenceGraph(mission);
    record << "\n"
           << name << " V=" << g.size() << " directed=" << g.directed()
           << " (source 0 where applicable, flow sink 5)\n";
    for (auto e : g.edges())
        record << e.id << " " << e.from << " to " << e.to << " weight " << e.weight << " capacity " << e.capacity
               << "\n";
    auto dump = [](const AlgorithmState &s) {
        record << s.event << " v=" << s.vertex << " e=" << s.edge << " pass=" << s.pass << " cycle=" << s.cycle
               << " components=" << s.components << " total=" << s.total << " cut=" << s.cutCapacity
               << " delta=" << s.bottleneck;
        print(record, "order", s.order);
        print(record, "parent", s.parent);
        print(record, "parentEdge", s.parentEdge);
        print(record, "frontier", s.frontier);
        print(record, "distance", s.distance);
        print(record, "component", s.component);
        print(record, "color", s.color);
        print(record, "indegree", s.indegree);
        print(record, "selected", s.selected);
        print(record, "discovery", s.discovery);
        print(record, "low", s.low);
        print(record, "bridges", s.bridges);
        print(record, "points", s.points);
        print(record, "flow", s.flow);
        print(record, "sourceSide", s.sourceSide);
        print(record, "path", s.path);
        record << "\n";
    };
    for (auto &state : r.states)
        dump(state);
    record << "Final ";
    dump(r);
    if (mission == 3 || mission == 4)
        print(record, "route", r.route(4));
    record << "\nVerified " << ok << "\n";
    check(ok && !r.states.empty(), name, referenceAnswer(mission).c_str());
}
void campaign()
{
    auto g = referenceGraph(2);
    auto b = bfs(g, 0), d = dfs(g, 0), c = components(g);
    evidence(2, "BFS", b,
             b.order == IDs{0, 1, 2, 3} && b.route(3) == IDs{0, 1, 3} && Validator::traversal(g, 0, b, true));
    evidence(2, "DFS", d, d.order == IDs{0, 1, 3, 2} && Validator::traversal(g, 0, d, false));
    evidence(2, "Components", c, c.components == 2 && c.cycle && Validator::districts(g, c));
    g = referenceGraph(3);
    auto p = dijkstra(g, 0);
    evidence(3, "Dijkstra", p,
             p.distance == Values{0, 3, 1, 4, 7} && p.route(4) == IDs{0, 2, 1, 3, 4} && Validator::shortest(g, 0, p));
    g = referenceGraph(4);
    p = bellmanFord(g, 0);
    evidence(4, "Bellman-Ford", p,
             p.distance == Values{0, 4, 1, 4, 6} && p.route(4) == IDs{0, 1, 2, 3, 4} && Validator::shortest(g, 0, p));
    for (int i : {5, 6})
    {
        g = referenceGraph(i);
        auto k = kruskal(g), a = prim(g, 0);
        evidence(i, i == 5 ? "Kruskal" : "Prim", i == 5 ? k : a,
                 k.total == a.total && a.total == (i == 5 ? 13 : 8) && Validator::tree(g, k) && Validator::tree(g, a));
    }
    g = referenceGraph(7);
    auto h = kahn(g);
    evidence(7, "Kahn", h, h.order == IDs{0, 1, 2, 3, 4} && Validator::schedule(g, h));
    swap(h.order[0], h.order[1]);
    check(Validator::schedule(g, h), "swap independent tasks 0 and 1", "accept");
    g = referenceGraph(8);
    auto a = bipartite(g);
    evidence(8, "Bipartite", a, a.color == IDs{0, 1, 1, 0, 1, 0} && Validator::coloring(g, a));
    g = referenceGraph(9);
    auto w = critical(g);
    evidence(9, "Low links", w, w.points.size() == 2 && w.bridges.size() == 3 && Validator::critical(g, w));
    g = referenceGraph(10);
    auto f = maxFlow(g, 0, 5);
    evidence(10, "Edmonds-Karp", f, f.total == 5 && f.selected == IDs{0, 1} && Validator::flow(g, 0, 5, f));
}
void cases()
{
    for (int n : {1, 4})
    {
        Graph g(n);
        for (int i = 1; i < n; i++)
            g.addEdge(i - 1, i);
        auto b = bfs(g, 0), d = dfs(g, 0), w = critical(g);
        check(Validator::traversal(g, 0, b, true) && Validator::traversal(g, 0, d, false) && !components(g).cycle &&
                  Validator::coloring(g, bipartite(g)),
              n == 1 ? "singleton" : "path 0-1-2-3", "all visited, acyclic, two-colorable");
        check(Validator::critical(g, w) && (int)w.bridges.size() == n - 1, n == 1 ? "one vertex" : "four vertex path",
              "all edges bridges, removal oracle agrees");
    }
    Graph g(4);
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    g.addEdge(3, 0);
    auto w = critical(g);
    check(w.points.empty() && w.bridges.empty() && Validator::critical(g, w), "square", "no cuts");
    auto k = kruskal(g), p = prim(g, 2);
    check(k.total == 3 && p.total == 3 && Validator::tree(g, k) && Validator::tree(g, p), "unit square",
          "both trees cost 3");
    g.addEdge(0, 2);
    auto a = bipartite(g);
    check(a.edge >= 0 && Validator::coloring(g, a), "square plus diagonal", "odd cycle conflict");
    Graph m(3);
    m.addEdge(0, 1);
    m.addEdge(0, 1);
    check(!prim(m, 0).connected && !kruskal(m).connected && critical(m).bridges.empty() && components(m).cycle,
          "parallel pair and isolate", "cycle, no MST or bridge");
    Graph d(5, true);
    d.addEdge(0, 1, 0);
    d.addEdge(1, 2, 2);
    d.addEdge(0, 2, 5);
    auto r = dijkstra(d, 0);
    check(r.distance == Values{0, 0, 2, INF, INF} && r.route(4).empty() && Validator::shortest(d, 0, r),
          "zero edge, alternate route, isolates", "0 0 2 INF INF");
    d.addEdge(3, 4, -2);
    d.addEdge(4, 3, 1);
    bool bad = false;
    try
    {
        dijkstra(d, 0);
    }
    catch (const invalid_argument &)
    {
        bad = true;
    }
    check(bad, "negative edge outside source component", "reject Dijkstra");
    r = bellmanFord(d, 0);
    check(!r.cycle && Validator::shortest(d, 0, r), "unreachable negative cycle", "ignore");
    d.addEdge(2, 3);
    r = bellmanFord(d, 0);
    check(r.cycle && Validator::shortest(d, 0, r), "reachable negative cycle", "detect");
    r = kahn(d);
    check(r.cycle && Validator::schedule(d, r), "3->4->3", "no schedule");
    Graph f(6, true);
    for (auto uv : vector<IDs>{{0, 1}, {0, 2}, {1, 3}, {1, 4}, {2, 3}, {3, 5}, {4, 5}})
        f.addEdge(uv[0], uv[1], 1, 1);
    r = maxFlow(f, 0, 5);
    check(r.total == 2 && r.flow[2] == 0 && Validator::flow(f, 0, 5, r), "unit network requiring cancellation of 1->3",
          "flow 2");
}
int main()
{
    report.open("tests/TestReport.txt");
    record.open("tests/Executions.txt");
    if (!report || !record)
    {
        cerr << "Run from project directory";
        return 2;
    }
    report << "Input | Expected | Actual check result\n";
    graphTests();
    campaign();
    cases();
    validatorTests();
    void gameplayTests();
    gameplayTests();
    cout << checks << " checks, " << failures << " failures\n";
    report << checks << " checks, " << failures << " failures\n";
    if (!failures)
        benchmark();
    return failures ? 1 : 0;
}

