#include "Validator.h"
#include <algorithm>
#include <numeric>
using namespace std;
namespace Validator
{
static bool valid(const Graph &g, int v)
{
    return v >= 0 && v < g.size();
}
static bool same(IDs a, IDs b)
{
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    return a == b;
}
static IDs reach(const Graph &g, int s, int skip = -1, int blocked = -1)
{
    IDs seen(g.size()), q{s};
    seen[s] = 1;
    for (size_t i = 0; i < q.size(); i++)
        for (auto a : g.neighbors(q[i]))
            if (a.id != skip && a.to != blocked && !seen[a.to])
            {
                seen[a.to] = 1;
                q.push_back(a.to);
            }
    return seen;
}
static bool link(const Graph &g, const Result &r, int v)
{
    if (!valid(g, r.parent[v]))
        return false;
    for (auto a : g.neighbors(r.parent[v]))
        if (a.to == v && a.id == r.parentEdge[v])
            return true;
    return false;
}
bool traversal(const Graph &g, int s, const Result &r, bool breadth)
{
    if (!valid(g, s) || r.parent.size() != g.vertices().size() || r.parentEdge.size() != r.parent.size() ||
        r.order.empty() || r.order.front() != s || r.parent[s] != -1)
        return false;
    IDs seen(g.size()), stack;
    int lastParent = 0;
    IDs index(g.size());
    for (int v : r.order)
    {
        if (!valid(g, v) || seen[v])
            return false;
        if (v != s)
        {
            if (!link(g, r, v) || !seen[r.parent[v]])
                return false;
            if (breadth)
            {
                if (index[r.parent[v]] < lastParent)
                    return false;
                lastParent = index[r.parent[v]];
            }
            else
            {
                while (!stack.empty() && stack.back() != r.parent[v])
                {
                    for (auto a : g.neighbors(stack.back()))
                        if (!seen[a.to])
                            return false;
                    stack.pop_back();
                }
                if (stack.empty())
                    return false;
            }
        }
        seen[v] = 1;
        index[v] = (int)stack.size();
        stack.push_back(v);
    }
    return seen == reach(g, s) && (!breadth || shortest(g, s, r, true));
}
bool shortest(const Graph &g, int s, const Result &r, bool unit)
{
    auto n = g.vertices().size();
    if (!valid(g, s))
        return false;
    if (r.cycle)
    {
        if (unit)
            return false;
        // Independent small-graph oracle: reachable negative diagonal.
        vector<Values> d(n, Values(n, INF));
        for (int i = 0; i < g.size(); i++)
        {
            d[i][i] = 0;
            for (auto a : g.neighbors(i))
                d[i][a.to] = min(d[i][a.to], (long long)g.edges()[a.id].weight);
        }
        for (int k = 0; k < g.size(); k++)
            for (int i = 0; i < g.size(); i++)
                for (int j = 0; j < g.size(); j++)
                    if (d[i][k] != INF && d[k][j] != INF)
                        d[i][j] = min(d[i][j], max(-INF, d[i][k] + d[k][j]));
        for (int i = 0; i < g.size(); i++)
            if (d[s][i] != INF && d[i][i] < 0)
                return true;
        return false;
    }
    if (r.distance.size() != n || r.parent.size() != n || r.parentEdge.size() != n || r.distance[s] != 0 ||
        r.parent[s] != -1)
        return false;
    auto seen = reach(g, s);
    for (int i = 0; i < g.size(); i++)
    {
        if (!seen[i])
        {
            if (r.distance[i] != INF || r.parent[i] != -1)
                return false;
            continue;
        }
        long long sum = 0;
        int count = 0;
        for (int v = i; v != s; v = r.parent[v])
        {
            if (++count >= g.size() || !link(g, r, v))
                return false;
            sum += unit ? 1 : g.edges()[r.parentEdge[v]].weight;
        }
        if (sum != r.distance[i])
            return false;
        for (auto a : g.neighbors(i))
            if (r.distance[a.to] > sum + (unit ? 1 : g.edges()[a.id].weight))
                return false;
    }
    return true;
}
bool tree(const Graph &g, const Result &r)
{
    if (g.directed() || !g.size())
        return false;
    auto seen = reach(g, 0);
    if (!r.connected)
        return find(seen.begin(), seen.end(), 0) != seen.end();
    if ((int)r.selected.size() != g.size() - 1)
        return false;
    Graph tree(g.size());
    long long total = 0;
    for (int id : r.selected)
    {
        if (id < 0 || id >= (int)g.edges().size())
            return false;
        auto e = g.edges()[id];
        tree.addEdge(e.from, e.to, e.weight);
        total += e.weight;
    }
    if (total != r.total || reach(tree, 0) != IDs(g.size(), 1))
        return false;
    // No cheaper edge may replace a tree edge across its cut.
    for (auto e : tree.edges())
    {
        auto side = reach(tree, e.from, e.id);
        for (auto f : g.edges())
            if (side[f.from] != side[f.to] && f.weight < e.weight)
                return false;
    }
    return true;
}
bool schedule(const Graph &g, const Result &r)
{
    if (!g.directed())
        return false;
    if (r.cycle)
    {
        for (auto e : g.edges())
            if (reach(g, e.to)[e.from])
                return true;
        return false;
    }
    IDs pos(g.size(), -1);
    int i = 0;
    for (int v : r.order)
    {
        if (!valid(g, v) || pos[v] != -1)
            return false;
        pos[v] = i++;
    }
    for (auto e : g.edges())
        if (pos[e.from] >= pos[e.to])
            return false;
    return i == g.size();
}
bool coloring(const Graph &g, const Result &r)
{
    if (g.directed() || r.color.size() != g.vertices().size())
        return false;
    if (r.edge >= 0)
    {
        if (r.edge >= (int)g.edges().size())
            return false;
        auto e = g.edges()[r.edge];
        // An even walk between endpoints plus the conflict edge proves an odd cycle.
        Graph parity(2 * g.size());
        for (auto f : g.edges())
        {
            parity.addEdge(2 * f.from, 2 * f.to + 1);
            parity.addEdge(2 * f.from + 1, 2 * f.to);
        }
        return r.color[e.from] >= 0 && r.color[e.from] <= 1 && r.color[e.from] == r.color[e.to] &&
               reach(parity, 2 * e.from)[2 * e.to];
    }
    for (int c : r.color)
        if (c != 0 && c != 1)
            return false;
    for (auto e : g.edges())
        if (r.color[e.from] == r.color[e.to])
            return false;
    return true;
}
static int countGroups(const Graph &g, int edge = -1, int vertex = -1)
{
    IDs visited(g.size());
    int count = 0;
    for (int i = 0; i < g.size(); i++)
        if (i != vertex && !visited[i])
        {
            count++;
            auto group = reach(g, i, edge, vertex);
            for (int j = 0; j < g.size(); j++)
                visited[j] |= group[j];
        }
    return count;
}
bool districts(const Graph &g, const Result &r)
{
    if (g.directed() || r.component.size() != g.vertices().size() || r.components != countGroups(g) ||
        r.cycle != ((int)g.edges().size() > g.size() - r.components))
        return false;
    for (int i = 0; i < g.size(); i++)
    {
        if (r.component[i] < 0 || r.component[i] >= r.components)
            return false;
        auto group = reach(g, i);
        for (int j = 0; j < g.size(); j++)
            if (group[j] != (r.component[i] == r.component[j]))
                return false;
    }
    return true;
}
bool critical(const Graph &g, const Result &r)
{
    if (g.directed())
        return false;
    int base = countGroups(g);
    IDs bridges, points;
    for (auto e : g.edges())
        if (countGroups(g, e.id) > base)
            bridges.push_back(e.id);
    for (int v = 0; v < g.size(); v++)
        if (countGroups(g, -1, v) > base)
            points.push_back(v);
    return same(points, r.points) && same(bridges, r.bridges);
}
bool flow(const Graph &g, int s, int t, const Result &r)
{
    if (!g.directed() || !valid(g, s) || !valid(g, t) || s == t || r.flow.size() != g.edges().size())
        return false;
    IDs side(g.size()), cut;
    Values balance(g.size());
    long long capacity = 0;
    for (int v : r.sourceSide)
    {
        if (!valid(g, v) || side[v])
            return false;
        side[v] = 1;
    }
    if (!side[s] || side[t])
        return false;
    for (auto e : g.edges())
    {
        auto f = r.flow[e.id];
        if (f < 0 || f > e.capacity)
            return false;
        balance[e.from] += f;
        balance[e.to] -= f;
        if (side[e.from] && !side[e.to])
        {
            capacity += e.capacity;
            cut.push_back(e.id);
        }
    }
    if (capacity != r.total || capacity != r.cutCapacity || !same(cut, r.selected))
        return false;
    for (int i = 0; i < g.size(); i++)
        if (balance[i] != (i == s ? capacity : i == t ? -capacity : 0))
            return false;
    return true;
}
} // namespace Validator
