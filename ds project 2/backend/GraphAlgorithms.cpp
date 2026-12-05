#include "GraphAlgorithms.h"
#include <algorithm>
#include <functional>
#include <numeric>
#include <queue>
using namespace std;
IDs Result::route(int t) const
{
    if (cycle || distance.at(t) == INF)
        return {};
    IDs answer;
    while (t != -1)
    {
        if (answer.size() >= parent.size())
            return {};
        answer.push_back(t);
        t = parent.at(t);
    }
    reverse(answer.begin(), answer.end());
    return answer;
}
namespace GraphAlgorithms
{
namespace
{
void require(bool ok)
{
    if (!ok)
        throw invalid_argument("Wrong graph type or input");
}
struct Run : Result
{
    bool trace;
    Run(bool record) : trace(record)
    {
    }
    void step(const char *label, int v = -1, int id = -1)
    {
        event = label;
        vertex = v;
        edge = id;
        if (trace)
            states.push_back(*this);
    }
    void start(const Graph &g, int s)
    {
        g.neighbors(s);
        parent.assign(g.size(), -1);
        parentEdge = parent;
        distance.assign(g.size(), INF);
        distance[s] = 0;
        step("Start", s);
    }
    void link(int u, Arc a, long long cost)
    {
        parent[a.to] = u;
        parentEdge[a.to] = a.id;
        distance[a.to] = cost;
    }
    void queueStep(const deque<int> &q, const char *label, int u)
    {
        if (trace)
            frontier.assign(q.begin(), q.end());
        step(label, u);
    }
};
using Heap = priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>>;
} // namespace
Result bfs(const Graph &g, int s, bool trace)
{
    Run r(trace);
    r.start(g, s);
    deque<int> q{s};
    if (trace)
        r.queueStep(q, "Initial queue", s);
    while (!q.empty())
    {
        int u = q.front();
        q.pop_front();
        r.order.push_back(u);
        for (auto a : g.neighbors(u))
            if (r.distance[a.to] == INF)
            {
                r.link(u, a, r.distance[u] + 1);
                q.push_back(a.to);
            }
        r.queueStep(q, "Expand", u);
    }
    return r;
}
static Run depth(const Graph &g, int s, bool forest, bool trace)
{
    Run r(trace);
    if (!forest)
        g.neighbors(s);
    r.component.assign(g.size(), -1);
    r.parent = r.parentEdge = r.component;
    function<void(int)> visit = [&](int u) {
        r.component[u] = r.components - 1;
        r.order.push_back(u);
        r.frontier.push_back(u);
        r.step("Enter", u);
        for (auto a : g.neighbors(u))
        {
            if (r.component[a.to] < 0)
            {
                r.parent[a.to] = u;
                r.parentEdge[a.to] = a.id;
                visit(a.to);
            }
            else if (!g.directed() && a.id != r.parentEdge[u] && !r.cycle)
            {
                r.cycle = true;
                r.step("Cycle", u, a.id);
            }
        }
        r.frontier.pop_back();
        r.step("Return", u);
    };
    for (int i = 0; i < (forest ? g.size() : 1); i++)
    {
        int root = forest ? i : s;
        if (r.component[root] < 0)
        {
            r.components++;
            visit(root);
        }
    }
    return r;
}
Result dfs(const Graph &g, int s, bool t)
{
    return depth(g, s, false, t);
}
Result components(const Graph &g, bool t)
{
    require(!g.directed());
    return depth(g, 0, true, t);
}
Result dijkstra(const Graph &g, int s, bool trace)
{
    for (auto e : g.edges())
        require(e.weight >= 0);
    Run r(trace);
    r.start(g, s);
    Heap q;
    q.push({0, s});
    while (!q.empty())
    {
        auto [cost, u] = q.top();
        q.pop();
        if (cost != r.distance[u])
            continue;
        r.order.push_back(u);
        r.step("Settle", u);
        for (auto a : g.neighbors(u))
        {
            auto next = cost + g.edges()[a.id].weight;
            if (next < r.distance[a.to])
            {
                r.link(u, a, next);
                q.push({next, a.to});
                r.step("Relax", a.to, a.id);
            }
        }
    }
    return r;
}
Result bellmanFord(const Graph &g, int s, bool trace)
{
    Run r(trace);
    r.start(g, s);
    for (int pass = 1; pass <= g.size(); pass++)
    {
        r.pass = pass;
        bool changed = false;
        auto relax = [&](int u, int v, Edge e) {
            if (r.distance[u] == INF)
                return;
            auto next = r.distance[u] + e.weight;
            if (next >= r.distance[v])
            {
                if (trace)
                    r.step("Keep", v, e.id);
                return;
            }
            if (pass == g.size())
            {
                r.cycle = true;
                r.step("Reachable negative cycle", v, e.id);
                return;
            }
            r.link(u, {v, e.id}, next);
            changed = true;
            r.step("Relax", v, e.id);
        };
        for (auto e : g.edges())
        {
            relax(e.from, e.to, e);
            if (!e.directed)
                relax(e.to, e.from, e);
            if (r.cycle)
                return r;
        }
        r.step("Pass complete");
        if (!changed)
            break;
    }
    return r;
}
struct UnionFind
{
    IDs parent, count;
    UnionFind(int n) : parent(n), count(n, 1)
    {
        iota(parent.begin(), parent.end(), 0);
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
            swap(a, b);
        parent[b] = a;
        count[a] += count[b];
        return true;
    }
};
Result kruskal(const Graph &g, bool trace)
{
    require(!g.directed());
    Run r(trace);
    UnionFind sets(g.size());
    auto edges = g.edges();
    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b) { return make_pair(a.weight, a.id) < make_pair(b.weight, b.id); });
    if (trace)
    {
        for (auto e : edges)
            r.frontier.push_back(e.id);
        for (int i = 0; i < g.size(); i++)
            r.component.push_back(i);
        r.step("Sorted edges");
    }
    for (auto e : edges)
    {
        if (trace)
            r.frontier.erase(r.frontier.begin());
        bool take = sets.join(e.from, e.to);
        if (trace)
        {
            r.component.clear();
            for (int i = 0; i < g.size(); ++i)
                r.component.push_back(sets.root(i));
            if (!take)
                r.rejected.push_back(e.id);
        }
        if (take)
        {
            r.selected.push_back(e.id);
            r.total += e.weight;
        }
        r.step(take ? "Accept" : "Reject cycle", -1, e.id);
    }
    r.connected = g.size() == 0 || (int)r.selected.size() == g.size() - 1;
    r.step(r.connected ? "Tree" : "Forest");
    return r;
}
Result prim(const Graph &g, int s, bool trace)
{
    require(!g.directed());
    g.neighbors(s);
    Run r(trace);
    Heap q;
    IDs used(g.size());
    auto add = [&](int u) {
        used[u] = 1;
        r.order.push_back(u);
        for (auto a : g.neighbors(u))
            if (!used[a.to])
                q.push({g.edges()[a.id].weight, a.id});
    };
    add(s);
    r.step("Start", s);
    while (!q.empty())
    {
        auto e = g.edges()[q.top().second];
        q.pop();
        int v = used[e.from] ? e.to : e.from;
        if (used[v])
            continue;
        add(v);
        r.total += e.weight;
        r.selected.push_back(e.id);
        r.step("Accept crossing edge", v, e.id);
    }
    r.connected = (int)r.order.size() == g.size();
    r.step(r.connected ? "Tree" : "No spanning tree");
    return r;
}
Result kahn(const Graph &g, bool trace)
{
    require(g.directed());
    Run r(trace);
    r.indegree.resize(g.size());
    deque<int> q;
    for (auto e : g.edges())
        r.indegree[e.to]++;
    for (int i = 0; i < g.size(); i++)
        if (!r.indegree[i])
            q.push_back(i);
    r.queueStep(q, "Ready", -1);

    while (!q.empty())
    {
        int u = q.front();
        q.pop_front();
        r.order.push_back(u);
        for (auto a : g.neighbors(u))
            if (--r.indegree[a.to] == 0)
                q.push_back(a.to);
        r.queueStep(q, "Schedule", u);
    }
    r.cycle = (int)r.order.size() != g.size();
    if (r.cycle)
        r.step("Directed cycle");
    return r;
}
Result bipartite(const Graph &g, bool trace)
{
    require(!g.directed());
    Run r(trace);
    r.color.assign(g.size(), -1);
    for (int i = 0; i < g.size(); i++)
        if (r.color[i] < 0)
        {
            deque<int> q{i};
            r.color[i] = 0;
            while (!q.empty())
            {
                int u = q.front();
                q.pop_front();
                for (auto a : g.neighbors(u))
                {
                    if (r.color[a.to] < 0)
                    {
                        r.color[a.to] = 1 - r.color[u];
                        q.push_back(a.to);
                    }
                    else if (r.color[a.to] == r.color[u])
                    {
                        r.step("Conflict", u, a.id);
                        return r;
                    }
                }
                r.queueStep(q, "Colour neighbors", u);
            }
        }
    r.step("Two groups");
    return r;
}
Result critical(const Graph &g, bool trace)
{
    require(!g.directed());
    Run r(trace);
    int time = 0;
    r.discovery.resize(g.size());
    r.low = r.discovery;
    function<void(int, int)> visit = [&](int u, int incoming) {
        r.discovery[u] = r.low[u] = ++time;
        int children = 0;
        bool cut = false;
        r.step("Discover", u);
        for (auto a : g.neighbors(u))
        {
            if (a.id == incoming)
                continue;
            int v = a.to;
            if (r.discovery[v])
                r.low[u] = min(r.low[u], r.discovery[v]);
            else
            {
                children++;
                visit(v, a.id);
                r.low[u] = min(r.low[u], r.low[v]);
                if (r.low[v] > r.discovery[u])
                    r.bridges.push_back(a.id);
                if (incoming != -1 && r.low[v] >= r.discovery[u])
                    cut = true;
            }
            r.step("Update low", u, a.id);
        }
        if (cut || (incoming == -1 && children > 1))
            r.points.push_back(u);
        r.step("Finish", u);
    };
    for (int i = 0; i < g.size(); i++)
        if (!r.discovery[i])
            visit(i, -1);
    return r;
}
Result maxFlow(const Graph &g, int s, int t, bool trace)
{
    require(g.directed() && s != t);
    g.neighbors(s);
    g.neighbors(t);
    Run r(trace);
    r.flow.resize(g.edges().size());
    // Each original edge has its own reverse residual arc.
    vector<vector<Arc>> adj(g.size());
    for (auto e : g.edges())
    {
        adj[e.from].push_back({e.to, e.id});
        adj[e.to].push_back({e.from, e.id});
    }
    auto residual = [&](int u, int id) {
        auto e = g.edges()[id];
        return u == e.from ? e.capacity - r.flow[id] : r.flow[id];
    };
    r.step("Zero flow", s);
    while (true)
    {
        r.parent.assign(g.size(), -1);
        r.parentEdge = r.parent;
        r.parent[s] = s;
        deque<int> q{s};
        while (!q.empty())
        {
            int u = q.front();
            q.pop_front();
            for (auto a : adj[u])
                if (r.parent[a.to] < 0 && residual(u, a.id) > 0)
                {
                    r.parent[a.to] = u;
                    r.parentEdge[a.to] = a.id;
                    q.push_back(a.to);
                }
        }
        if (r.parent[t] < 0)
            break;
        r.bottleneck = INF;
        r.path = {t};
        for (int v = t; v != s; v = r.parent[v])
        {
            int u = r.parent[v];
            r.bottleneck = min(r.bottleneck, residual(u, r.parentEdge[v]));
            r.path.push_back(u);
        }
        reverse(r.path.begin(), r.path.end());
        r.step("Augmenting path");
        for (int v = t; v != s; v = r.parent[v])
        {
            int id = r.parentEdge[v];
            r.flow[id] += g.edges()[id].from == r.parent[v] ? r.bottleneck : -r.bottleneck;
        }
        r.total += r.bottleneck;
        r.step("Push flow");
    }
    for (int i = 0; i < g.size(); i++)
        if (r.parent[i] >= 0)
            r.sourceSide.push_back(i);
    for (auto e : g.edges())
        if (r.parent[e.from] >= 0 && r.parent[e.to] < 0)
        {
            r.selected.push_back(e.id);
            r.cutCapacity += e.capacity;
        }
    r.step("Minimum cut");
    return r;
}
} // namespace GraphAlgorithms
