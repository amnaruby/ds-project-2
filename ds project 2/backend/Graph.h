#pragma once
#include <stdexcept>
#include <string>
#include <vector>
using IDs = std::vector<int>;
using Values = std::vector<long long>;
struct Vertex
{
    int id;
    std::string label;
    float x, y;
};
struct Edge
{
    int id, from, to, weight, capacity;
    bool directed;
};
struct Arc
{
    int to, id;
};
class Graph
{
    std::vector<Vertex> nodes;
    std::vector<Edge> links;
    std::vector<std::vector<Arc>> adj;
    bool oneWay;

  public:
    explicit Graph(int n = 0, bool directed = false);
    int addVertex(std::string label, float x, float y);
    int addEdge(int from, int to, int weight = 1, int capacity = 0);
    int size() const
    {
        return (int)nodes.size();
    }
    bool directed() const
    {
        return oneWay;
    }
    const auto &vertices() const
    {
        return nodes;
    }
    const auto &edges() const
    {
        return links;
    }
    const auto &neighbors(int v) const
    {
        return adj.at(v);
    }
    int degree(int v) const
    {
        return (int)neighbors(v).size();
    }
    std::vector<IDs> matrix() const;
};
