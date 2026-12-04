#include "Graph.h"
Graph::Graph(int n, bool directed) : oneWay(directed)
{
    if (n < 0)
        throw std::invalid_argument("Negative size");
    for (int i = 0; i < n; i++)
        addVertex(std::to_string(i), 0, 0);
}
int Graph::addVertex(std::string label, float x, float y)
{
    int id = size();
    nodes.push_back({id, label, x, y});
    adj.emplace_back();
    return id;
}
int Graph::addEdge(int from, int to, int weight, int capacity)
{
    (void)nodes.at(from);
    (void)nodes.at(to);
    if (capacity < 0)
        throw std::invalid_argument("Negative capacity");
    int id = (int)links.size();
    links.push_back({id, from, to, weight, capacity, oneWay});
    adj[from].push_back({to, id});
    if (!oneWay)
        adj[to].push_back({from, id});
    return id;
}
std::vector<IDs> Graph::matrix() const
{
    std::vector<IDs> m(size(), IDs(size()));
    for (int u = 0; u < size(); u++)
        for (auto a : adj[u])
            m[u][a.to]++;
    return m;
}
