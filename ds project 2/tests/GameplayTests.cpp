#include "../gameplay/Attempt.h"
#include "../gameplay/Campaign.h"
#include "Test.h"
#include <algorithm>
#include <chrono>
using namespace std;
void gameplayTests()
{
    Attempt a;
    vector<IDs> plays = {{1, 2, 1, 2},
                         {0, 1, 2, 3, 0, 1, 3, 2, 4, 1, 2, 0},
                         {0, 2, 1, 3, 4, 2, 1, 3, 4},
                         {1, 0, 0, 1, 2, 3, 4},
                         {1, 1, 0, 1, 0, 1},
                         {4, 6, 3, 2, 1},
                         {1, 3, 0, 2, 4},
                         {1, 0, 0, 1, 0, 1},
                         {3, 1, 5, 3, 4},
                         {0, 1, 3, 5, 1, 0, 0, 2, 4, 5, 1, 0, 0, 1, 2, 4, 5, 0, 0, 0}};
    for (int i = 0; i < 10; i++)
    {
        a.open(i);
        string label = "Mission " + to_string(i + 1);
        check(!a.valid() && a.stars() == 0, (label + " before input").c_str(), "no automatic clear");
        bool accepted = true;
        for (int x : plays[i])
        {
            if (!a.submit(x))
            {
                cerr << label << " failed at " << a.cursor << " input " << x << " " << a.feedback << endl;
                accepted = false;
                break;
            }
            if (!a.done() && a.valid())
                accepted = false;
        }
        check(accepted && a.valid() && a.stars() == 3 && !a.submit(0), (label + " complete play").c_str(),
              "valid, 3 stars, extra input ignored");
        if (i == 2)
            check(a.heat == 7 && a.budget == 13 && a.cost == 7, "Dijkstra route", "7 heat and cost, cap 13");
        if (i == 3)
            check(a.heat == 8 && a.cost == 6 && a.graph.edges()[2].weight == -3, "negative toll",
                  "8 heat, cost 6, original weight -3");
    }
    a.open(0);
    check(!a.submit(0) && a.cursor == 0 && !a.valid(), "wrong degree", "retry same question");
    for (int x : plays[0])
        a.submit(x);
    check(a.stars() == 1 && a.heat == 0, "one incorrect answer then correct", "one star, no heat");
    a.open(0);
    for (int i = 0; i < 3; i++)
        a.submit(0);
    check(!a.failed() && a.submit(1) && !a.stars() && a.mistakes == 3, "three non-route errors", "retry without heat");
    a.open(2);
    for (int j = 0; j < 5; j++)
        a.submit(plays[2][j]);
    a.submit(1);
    a.submit(4);
    check(a.failed() && a.heat == 13 && !a.stars(), "0-1-4", "heat exhausted at exactly 13");
    a.open(2);
    for (int j = 0; j < 5; j++)
        a.submit(plays[2][j]);
    a.submit(1);
    a.submit(3);
    a.submit(4);
    check(a.cost == 8 && a.stars() == 2, "route cost 8 vs 7", "two stars");
    check(rating(true, true, 10, 8, 1) == 2 && rating(true, true, 11, 8, 1) == 1 && rating(false, false, 0, 0, 0) == 0,
          "125 percent boundary and invalid", "2, 1, 0");
    a.open(6);
    check(!a.submit(4) && a.player.order.empty(), "blocked task", "no progress");
    a.open(7);
    a.submit(0);
    check(!a.submit(0) && a.player.color[1] == -1, "conflicting crews", "reject");
    a.open(8);
    check(!a.submit(0) && a.player.points.empty(), "false articulation point", "reject");
    a.open(9);
    check(!a.submit(5) && a.walk.empty() && a.available == IDs{0}, "jump directly to sink", "reject");
    a.open(0);
    check(a.feedback.empty() && !a.heat && !a.mistakes && a.answers.empty() && !a.valid(), "restart", "fresh attempt");
    for (int i = 0; i < 10; i++)
    {
        a.open(i);
        bool ok = true;
        int count = 0;
        while (!a.done() && count++ < 45)
        {
            auto pos = a.cursor;
            int hints = a.hints;
            for (int j = 1; j <= 3; ++j)
            {
                a.hint();
                ok = ok && a.help == j && !a.guidance.empty() && a.cursor == pos && a.hints == hints + j;
            }
            if (!a.submit(a.suggestion()))
            {
                ok = false;
                break;
            }
        }
        check(ok && a.valid() && a.stars() == 3 && a.mistakes == 0,
              ("Hints at every decision " + to_string(i + 1)).c_str(), "three stages, free, legal suggestion");
    }
    a.open(1);
    for (int x : {0, 2, 1, 3, 0, 2, 1, 3, 5, 2, 1, 0})
        a.submit(x);
    check(a.valid() && !a.mistakes, "alternate BFS, DFS, separate group and reverse cycle", "accept");
    a.open(9);
    for (int x : {0, 2, 4, 5, 1, 0, 0, 1, 3, 5, 1, 0, 0, 1, 2, 4, 5, 0, 0, 0})
        a.submit(x);
    check(a.valid() && a.player.total == 5 && a.player.cutCapacity == 5 && !a.mistakes,
          "alternative shortest augmenting path first", "flow equals cut");
    a.open(5);
    for (int x : {1, 2, 1, 3, 6})
        a.submit(x);
    check(a.valid() && a.player.total == 8, "Prim different starting vertex", "minimum tree");
    a.open(8);
    a.submit(0);
    check(!a.groups.empty() && !a.valid(), "remove noncritical node", "preview only");
    a.open(9);
    a.submit(0);
    check(a.available == IDs{1, 2}, "two shortest openings", "both available");
    a.submit(1);
    check(!a.submit(2) && a.walk == IDs{0, 1}, "open but longer supply path", "reject detour");
    a.submit(3);
    a.submit(5);
    check(!a.submit(0) && a.player.total == 0, "wrong bottleneck", "flow unchanged");
    check(a.submit(1) && a.player.total == 0, "load selected", "await dispatch");
    check(a.undoHop() && a.walk == IDs{0, 1, 3} && a.player.total == 0, "undo pending dispatch", "capacity unchanged");
    check(a.submit(5) && a.submit(1) && a.submit(0) && a.player.total == 2 && !a.undoHop(), "dispatch once",
          "two units committed");
    a.open(0);
    a.hint();
    a.open(0);
    check(!a.help && !a.hints && a.guidance.empty(), "hint reset", "no stale help");
    Graph split(5);
    split.addEdge(0, 1, 2);
    split.addEdge(2, 3, 4);
    split.addEdge(3, 4, 1);
    auto forest = kruskal(split);
    check(Validator::tree(split, forest) && Validator::tree(split, prim(split, 2)),
          "disconnected forest and Prim component", "both valid");
    forest.selected.pop_back();
    check(!Validator::tree(split, forest), "incomplete forest", "reject");
    Graph g(2);
    g.addEdge(0, 0);
    g.addEdge(0, 1);
    g.addEdge(0, 1);
    check(g.degree(0) == 4 && g.matrix()[0] == IDs{2, 2} && g.edges().size() == 3 && critical(g).bridges.empty(),
          "loop and parallel streets", "correct degrees and no bridge");
    auto m = referenceGraph(5);
    auto tree = kruskal(m);
    tree.selected[0] = 100;
    check(!Validator::tree(m, tree), "invalid edge ID", "reject");
    Graph h(4);
    h.addEdge(0, 1);
    h.addEdge(0, 2);
    h.addEdge(1, 3);
    h.addEdge(2, 3);
    auto b = bfs(h, 0);
    b.parent[3] = 2;
    b.parentEdge[3] = 3;
    check(!Validator::traversal(h, 0, b, true), "later BFS parent steals discovered child", "reject");
    a.openGraph(1, Graph(1));
    a.submit(0);
    check(a.phase == 1 && a.view.frontier.empty() && a.view.order == IDs{0}, "last BFS pop",
          "empty queue and completed order");
    Graph islands(5);
    islands.addEdge(1, 2);
    islands.addEdge(3, 4);
    a.openGraph(1, islands);
    for (int x : {0, 0, 4, 1})
        a.submit(x);
    check(a.valid() && a.player.components == 3, "three separate groups", "distinct components");
    Graph diamond(4, true);
    diamond.addEdge(0, 1);
    diamond.addEdge(0, 2);
    diamond.addEdge(1, 3);
    diamond.addEdge(2, 3);
    for (int first : {1, 2})
    {
        a.openGraph(2, diamond);
        a.submit(0);
        a.submit(first);
        a.submit(3);
        check(a.cursor == 2 && a.player.parent[3] == first, "higher tentative cost", "reject before tie resolved");
        for (int x : {3 - first, 3, first, 3})
            a.submit(x);
        check(a.valid() && a.player.parent[3] == first, "equal Dijkstra costs", "either parent");
    }
    Graph square(4);
    for (int i = 0; i < 4; i++)
        square.addEdge(i, (i + 1) % 4);
    for (int first : {0, 3})
    {
        a.openGraph(4, square);
        for (int x : {first, 1, 1, 1, 2, 1})
            a.submit(x);
        check(a.valid() && a.player.selected.front() == first, "equal Kruskal weights", "alternative spanning tree");
    }
    for (int edge : {0, 3})
    {
        a.openGraph(5, square);
        a.submit(0);
        a.submit(edge);
        while (!a.done() && !a.available.empty())
            if (!a.submit(a.available.front()))
                break;
        check(a.valid() && a.player.selected.front() == edge, "Prim tied crossing edges", "both starts valid");
    }
    Graph triangle(4);
    triangle.addEdge(0, 1);
    triangle.addEdge(1, 2);
    triangle.addEdge(0, 2);
    triangle.addEdge(2, 3, 2);
    a.openGraph(4, triangle);
    check(!a.submit(3), "Kruskal expensive edge", "reject before cheaper streets");
    for (int x : {0, 1, 1, 1})
        a.submit(x);
    check(!a.submit(1) && a.submit(0) && a.submit(1) && a.valid(), "Kruskal cycle", "require skip then connect");
    a.open(6);
    IDs permutation = {0, 1, 2, 3, 4};
    int orders = 0;
    bool all = true;
    do
    {
        IDs rank(5);
        for (int i = 0; i < 5; i++)
            rank[permutation[i]] = i;
        bool legal = true;
        for (auto e : a.graph.edges())
            if (rank[e.from] >= rank[e.to])
                legal = false;
        if (legal)
        {
            orders++;
            a.open(6);
            for (int v : permutation)
                a.submit(v);
            all = all && a.valid();
        }
    } while (next_permutation(permutation.begin(), permutation.end()));
    check(all && orders > 1, "all legal campaign schedules", "every ordering accepted");
    for (int color : {0, 1})
    {
        a.open(7);
        a.submit(color);
        while (!a.done())
            if (!a.submit(a.suggestion()))
                break;
        check(a.valid(), "either starting colour", "proper coloring");
    }
    Graph chain(4, true);
    chain.addEdge(2, 3);
    chain.addEdge(1, 2, -1);
    chain.addEdge(0, 1, 3);
    auto result = bellmanFord(chain, 0);
    check(result.distance[3] == 3 && !result.cycle && result.states.back().event == "Cycle check complete",
          "reverse edge order", "three passes");
    chain.addEdge(2, 1, -1);
    check(bellmanFord(chain, 0).cycle, "reachable negative loop", "detected");
    a.open(3);
    int steps = 0;
    while (a.reviewing())
    {
        a.advanceReview();
        steps++;
    }
    check(steps > 0 && a.bellFrame == a.checkpoints.front(), "review steps", "pause before decision");
    auto path = filesystem::temp_directory_path() /
                ("vh-test-" + to_string(chrono::steady_clock::now().time_since_epoch().count()) + ".txt");
    Campaign c, l;
    check(!c.load(path) && c.unlocked(0) && !c.unlocked(1), "missing file", "new campaign");
    check(c.award(0, 3, path) && l.load(path) && l.best[0] == 3 && l.unlocked(1) && !l.unlocked(2),
          "fresh campaign object loads save", "next unlocked");
    check(l.award(1, 2, path) && l.award(0, 1, path) && c.load(path) && c.best[0] == 3 && c.best[1] == 2 &&
              c.unlocked(2),
          "replay with lower score", "best retained");
    bool saved = true;
    for (int i = 0; i < 20; i++)
        saved = saved && c.award(1, 2, path) && l.load(path) && l.best[1] == 2;
    check(saved, "20 consecutive replacements", "reload best scores");
    for (string data :
         {"", "VH2 1 2", "VH2 4 0 0 0 0 0 0 0 0 0", "VH2 0 3 0 0 0 0 0 0 0 0", "VH2 1 0 0 0 0 0 0 0 0 0 junk"})
    {
        ofstream(path, ios::trunc) << data;
        check(!l.load(path) && !l.unlocked(1), "malformed save", "safe reset");
    }
    filesystem::remove(path);
}
