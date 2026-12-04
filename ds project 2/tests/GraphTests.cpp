#include "Test.h"
void graphTests()
{
    auto g = referenceGraph(1);
    IDs neighbors;
    for (auto a : g.neighbors(1))
        neighbors.push_back(a.to);
    check(g.degree(1) == 3 && neighbors == IDs{0, 2, 3} && g.matrix()[0][3] == 0 && g.edges().size() == 5,
          "1.1 Map the City", "degree 3, neighbors 0 2 3, no 0-3, five edges");
    Graph d(2, true);
    d.addEdge(0, 1, 4, 7);
    check(d.degree(1) == 0 && d.edges()[0].capacity == 7 && d.matrix()[0][1] == 1, "0->1 capacity 7",
          "outdegree(1) 0, forward arc only");
    bool bad = false;
    try
    {
        d.addEdge(0, 2);
    }
    catch (const std::out_of_range &)
    {
        bad = true;
    }
    check(bad, "missing endpoint", "exception");
}
