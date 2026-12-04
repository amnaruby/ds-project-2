#include "Test.h"
void validatorTests()
{
    auto g = referenceGraph(2);
    auto b = bfs(g, 0);
    b.order.push_back(1);
    check(!Validator::traversal(g, 0, b, true), "duplicate visit", "reject");
    auto d = referenceGraph(3);
    auto p = dijkstra(d, 0);
    p.distance[4]++;
    check(!Validator::shortest(d, 0, p), "wrong route cost", "reject");
    auto m = referenceGraph(5);
    auto k = kruskal(m);
    k.selected = {0, 1, 2, 5};
    k.total = 12;
    check(!Validator::tree(m, k), "cycle and isolated node", "reject");
    auto h = referenceGraph(7);
    auto a = kahn(h);
    std::reverse(a.order.begin(), a.order.end());
    check(!Validator::schedule(h, a), "reversed order", "reject");
    auto c = referenceGraph(8);
    auto r = bipartite(c);
    r.color[1] = 0;
    check(!Validator::coloring(c, r), "same color neighbors", "reject");
    auto w = referenceGraph(9);
    auto z = critical(w);
    z.points.clear();
    check(!Validator::critical(w, z), "missing cut vertices", "reject");
    auto f = referenceGraph(10);
    auto v = maxFlow(f, 0, 5);
    v.flow[0]++;
    check(!Validator::flow(f, 0, 5, v), "over capacity", "reject");
    v = maxFlow(f, 0, 5);
    v.flow[3]--;
    check(!Validator::flow(f, 0, 5, v), "broken conservation", "reject");
}
