#pragma once
#include "Graph.h"
constexpr long long INF = 1LL << 62;
struct AlgorithmState
{
    std::string event;
    int vertex = -1, edge = -1, pass = 0, components = 0;
    bool cycle = false, connected = true;
    long long total = 0, cutCapacity = 0, bottleneck = 0;
    IDs rejected, order, parent, parentEdge, frontier, component, color, indegree, selected, discovery, low, bridges,
        points, sourceSide, path;
    Values distance, flow;
};
struct Result : AlgorithmState
{
    std::vector<AlgorithmState> states;
    IDs route(int target) const;
};
