#include "ReferenceGraphs.h"
Graph referenceGraph(int mission)
{
    const float x[] = {60, 230, 230, 410, 410, 590}, y[] = {200, 75, 325, 75, 325, 200};
    if (mission < 1 || mission > 10)
        throw std::out_of_range("Mission");
    const int sizes[] = {0, 5, 6, 5, 5, 5, 5, 5, 6, 6, 6};
    Graph g(0, mission == 3 || mission == 4 || mission == 7 || mission == 10);
    for (int i = 0; i < sizes[mission]; i++)
        g.addVertex(i == 0 ? "Vault" : i == sizes[mission] - 1 ? "Airfield" : std::to_string(i), x[i], y[i]);
    switch (mission)
    {
    case 1: // Map the City
        g.addEdge(0, 1);
        g.addEdge(0, 2);
        g.addEdge(1, 2);
        g.addEdge(1, 3);
        g.addEdge(3, 4);
        break;
    case 2: // Scout the Districts
        g.addEdge(0, 1);
        g.addEdge(1, 3);
        g.addEdge(0, 2);
        g.addEdge(1, 2);
        g.addEdge(4, 5);
        break;
    case 3: // Fastest Escape
        g.addEdge(0, 1, 4);
        g.addEdge(0, 2, 1);
        g.addEdge(2, 1, 2);
        g.addEdge(1, 3, 1);
        g.addEdge(2, 3, 7);
        g.addEdge(3, 4, 3);
        g.addEdge(1, 4, 9);
        break;
    case 4: // Toll Trap
        g.addEdge(0, 1, 4);
        g.addEdge(0, 2, 5);
        g.addEdge(1, 2, -3);
        g.addEdge(2, 3, 3);
        g.addEdge(1, 3, 7);
        g.addEdge(3, 4, 2);
        break;
    case 5: // Build the Tunnel
        g.addEdge(0, 1, 1);
        g.addEdge(0, 2, 3);
        g.addEdge(1, 2, 2);
        g.addEdge(1, 3, 4);
        g.addEdge(2, 3, 5);
        g.addEdge(3, 4, 6);
        g.addEdge(2, 4, 8);
        break;
    case 6: // Power the District
        g.addEdge(0, 1, 5);
        g.addEdge(0, 2, 2);
        g.addEdge(1, 2, 1);
        g.addEdge(1, 3, 3);
        g.addEdge(2, 3, 4);
        g.addEdge(2, 4, 7);
        g.addEdge(3, 4, 2);
        break;
    case 7: // Schedule the Heist
        g.addEdge(0, 2);
        g.addEdge(1, 2);
        g.addEdge(1, 3);
        g.addEdge(2, 4);
        g.addEdge(3, 4);
        break;
    case 8: // Crew Assignment
        g.addEdge(0, 1);
        g.addEdge(1, 3);
        g.addEdge(3, 2);
        g.addEdge(2, 0);
        g.addEdge(3, 4);
        g.addEdge(4, 5);
        break;
    case 9: // Find the Weak Point
        g.addEdge(0, 1);
        g.addEdge(1, 2);
        g.addEdge(2, 0);
        g.addEdge(1, 3);
        g.addEdge(3, 4);
        g.addEdge(3, 5);
        break;
    case 10: // Escape Capacity
        g.addEdge(0, 1, 1, 3);
        g.addEdge(0, 2, 1, 2);
        g.addEdge(1, 2, 1, 1);
        g.addEdge(1, 3, 1, 3);
        g.addEdge(2, 4, 1, 3);
        g.addEdge(3, 4, 1, 1);
        g.addEdge(3, 5, 1, 2);
        g.addEdge(4, 5, 1, 3);
        break;
    }
    return g;
}
std::string referenceAnswer(int mission)
{
    switch (mission)
    {
    case 1:
        return "degree(1)=3, neighbors 0 2 3, matrix[0][3]=0, 5 edges";
    case 2:
        return "BFS 0 1 2 3, DFS 0 1 3 2, groups 0123 / 45, cycle 0120";
    case 3:
        return "distances 0 3 1 4 7, path 0 2 1 3 4";
    case 4:
        return "distances 0 4 1 4 6, path 0 1 2 3 4, no negative cycle";
    case 5:
        return "edge IDs 0 2 3 5, weight 13";
    case 6:
        return "edge IDs 1 2 3 6, weight 8";
    case 7:
        return "one order 0 1 2 3 4";
    case 8:
        return "groups 0 3 5 / 1 2 4";
    case 9:
        return "points 1 3, bridge IDs 3 4 5";
    case 10:
        return "flow 5, cut IDs 0 1, source side 0";
    default:
        throw std::out_of_range("Mission");
    }
}
