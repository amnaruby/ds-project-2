#include "AppState.h"
#include "../backend/GraphAlgorithms.h"
#include "../backend/ReferenceGraphs.h"
#include "../backend/Validator.h"
#include <iostream>

using namespace std;

namespace GUI
{
void PrepareMission(int index)
{
    mission = index;
    traversalMode = 0;
    graph = referenceGraph(mission + 1);
    result = Result{};
    stateIndex = 0;
    selectedVertex = -1;
    selectedEdge = -1;
    validated = false;
    passed = false;
    mistakes = 0;
    heat = 0;
    page = 3;
    cout << "Opened mission " << mission + 1 << ": " << MissionNames[mission] << "." << endl;
}

void RunAlgorithm()
{
    switch (mission)
    {
    case 1:
        if (traversalMode == 0)
        {
            result = GraphAlgorithms::bfs(graph, 0);
        }
        else if (traversalMode == 1)
        {
            result = GraphAlgorithms::dfs(graph, 0);
        }
        else
        {
            result = GraphAlgorithms::components(graph);
        }
        break;
    case 2:
        result = GraphAlgorithms::dijkstra(graph, 0);
        break;
    case 3:
        result = GraphAlgorithms::bellmanFord(graph, 0);
        break;
    case 4:
        result = GraphAlgorithms::kruskal(graph);
        break;
    case 5:
        result = GraphAlgorithms::prim(graph, 0);
        break;
    case 6:
        result = GraphAlgorithms::kahn(graph);
        break;
    case 7:
        result = GraphAlgorithms::bipartite(graph);
        break;
    case 8:
        result = GraphAlgorithms::critical(graph);
        break;
    case 9:
        result = GraphAlgorithms::maxFlow(graph, 0, graph.size() - 1);
        break;
    default:
        return;
    }

    if (mission == 2 && !result.distance.empty() && result.distance[graph.size() - 1] < INF)
    {
        heat = (int)result.distance[graph.size() - 1];
    }
    else if (mission == 3)
    {
        const IDs route = result.route(graph.size() - 1);
        if (route.empty())
        {
            heat = 0;
        }
        else
        {
            heat = ((int)route.size() - 1) * 2;
        }
    }

    stateIndex = 0;
    validated = false;
}

bool ValidateMission()
{
    if (mission != 0 && (result.states.empty() || stateIndex != (int)result.states.size() - 1))
    {
        return false;
    }

    switch (mission)
    {
    case 0:
        return selectedVertex == 1 && graph.degree(1) == 3 && graph.edges().size() == 5 && graph.matrix()[0][3] == 0;
    case 1:
        if (traversalMode == 0)
        {
            return Validator::traversal(graph, 0, result, true);
        }
        if (traversalMode == 1)
        {
            return Validator::traversal(graph, 0, result, false);
        }
        return Validator::districts(graph, result) && result.cycle;
    case 2:
        return Validator::shortest(graph, 0, result);
    case 3:
        return Validator::shortest(graph, 0, result);
    case 4:
    case 5:
        return result.connected && Validator::tree(graph, result);
    case 6:
        return Validator::schedule(graph, result);
    case 7:
        return Validator::coloring(graph, result);
    case 8:
        return Validator::critical(graph, result);
    case 9:
        return Validator::flow(graph, 0, graph.size() - 1, result);
    default:
        return false;
    }
}
}

