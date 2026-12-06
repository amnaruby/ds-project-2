#include "AppState.h"
#include <algorithm>
#include <cstdio>
#include <iostream>

using namespace std;

namespace GUI
{
namespace
{
void DrawIDList(const char *label, const IDs &ids, int x, int y, int width = 310)
{
    DrawUIText(label, x, y, 17, TextMuted);
    int cursorX = x + (int)MeasureUIText(label, 17) + 8;

    for (int i = 0; i < (int)ids.size(); ++i)
    {
        char item[16] = {};
        snprintf(item, sizeof(item), "%d ", ids[i]);
        const int itemWidth = (int)MeasureUIText(item, 17);

        if (cursorX + itemWidth > x + width)
        {
            y += 20;
            cursorX = x;
        }

        DrawUIText(item, cursorX, y, 17, TextMain);
        cursorX += itemWidth;
    }
}

} // namespace
void Detailed(const AlgorithmState *s)
{
    DrawPanel(886, 115, 355, 482, showingDemo ? "DEMO STATE" : "YOUR STATE");
    DrawRectangle(894, 158, 339, 433, Background);
    int y = 161;
    auto line = [&](string text, Color c) {
        FitText(text.c_str(), 906, y, 324, 19, c);
        y += 22;
    };
    auto list = [&](string name, const IDs &values) {
        if (!values.empty())
        {
            DrawIDList(name.c_str(), values, 906, y, 330);
            y += 22;
        }
    };
    if (!s->event.empty())
        line(s->event, Gold);
    if (s->vertex >= 0)
        line("Current vertex " + to_string(s->vertex), Gold);
    if (s->edge >= 0)
        line("Current street E" + to_string(s->edge), Gold);
    if (mission == 1 && !showingDemo && game.phase == 1)
        line("DFS by street ID, lowest first", TextMuted);
    list(mission == 2 ? "Settled" : "Order", s->order);
    if (mission == 2)
    {
        IDs pending;
        for (int v = 0; v < graph.size(); v++)
            if (find(s->order.begin(), s->order.end(), v) == s->order.end())
                pending.push_back(v);
        list("Unsettled", pending);
    }
    if (mission == 9 && s->bottleneck && (s->event == "Augmenting path" || s->event == "Push flow"))
        line("Bottleneck " + to_string(s->bottleneck), Gold);
    list(mission == 4   ? "Sorted IDs"
         : mission == 6 ? "Ready"
         : mission == 1 && ((showingDemo && s->event.find("BFS") != 0) || (!showingDemo && game.phase == 1)) ? "Stack"
                                                                                                             : "Queue",
         s->frontier);
    list(mission == 4 ? "Union roots" : "Components", s->component);
    if (s->cycle)
        line("Cycle detected", Red);
    if (s->pass)
        line("Pass " + to_string(s->pass), Gold);
    if (!s->distance.empty())
    {
        line("ID      Distance       Parent", TextMuted);
        for (int i = 0; i < graph.size(); i++)
        {
            string dist = s->distance[i] == INF ? "inf" : to_string(s->distance[i]);
            line(to_string(i) + "            " + dist + "                 " +
                     (s->parent[i] < 0 ? "-" : to_string(s->parent[i])),
                 TextMain);
        }
    }
    list("Indegree", s->indegree);
    if (!s->color.empty())
    {
        line("A = 0   B = 1   Unassigned = -1", TextMuted);
        list("Crews", s->color);
    }
    list("Discovery", s->discovery);
    list("Low", s->low);
    list("Cut vertices", s->points);
    list("Bridges", s->bridges);
    list(mission == 9 ? "Cut IDs" : "Accepted", s->selected);
    list("Rejected", s->rejected);
    if (mission == 4 || mission == 5)
    {
        line("Tree weight " + to_string(s->total), Green);
        if (mission == 5)
        {
            IDs candidates;
            for (auto e : graph.edges())
            {
                auto inside = [&](int v) { return find(s->order.begin(), s->order.end(), v) != s->order.end(); };
                if (inside(e.from) != inside(e.to))
                    candidates.push_back(e.id);
            }
            list("Crossing", candidates);
        }
        for (auto e : graph.edges())
            line(TextFormat("E%d     %d - %d     cost %d", e.id, e.from, e.to, e.weight), TextMuted);
    }
    list("Path", s->path);
    if (!s->flow.empty())
    {
        line(TextFormat("Flow %lld    Cut %lld", s->total, s->cutCapacity), Green);
        list("Source side", s->sourceSide);
        line("Street       Forward      Reverse", TextMuted);
        for (auto e : graph.edges())
            line(TextFormat("%d -> %d             %lld                 %lld", e.from, e.to, e.capacity - s->flow[e.id],
                            s->flow[e.id]),
                 TextMain);
    }
    if (selectedEdge >= 0)
    {
        auto e = graph.edges()[selectedEdge];
        line(TextFormat("E%d   %d to %d   w %d   cap %d", e.id, e.from, e.to, e.weight, e.capacity), Gold);
    }
    else if (selectedVertex >= 0)
        line(TextFormat("Vertex %d   degree %d", selectedVertex, graph.degree(selectedVertex)), Blue);
}
} // namespace GUI

namespace GUI
{
void DrawStatePanel(const AlgorithmState *s)
{
    if ((details || showingDemo) && mission)
    {
        Detailed(s);
        return;
    }
    struct Card
    {
        const char *name;
        const char *explanation;
        const char *goal;
    };
    static const Card cards[] = {
        {"Graph Representations",
         "Shows how a graph can be stored as an adjacency list, adjacency matrix, or edge list.",
         "Read the records to identify streets."},
        {"BFS and DFS",
         "BFS explores nearby vertices first, while DFS follows a path as far as possible before backtracking.",
         "Explore from 0, find groups and trace a loop."},
        {"Dijkstra's Algorithm",
         "Finds the shortest paths from a starting vertex when all edge weights are nonnegative.",
         "Settle the lowest cost, then reach 4."},
        {"Bellman-Ford Algorithm",
         "Finds shortest paths even when edges have negative weights and checks for reachable negative-weight cycles.",
         "Compare tolls, check for a cycle and reach 4."},
        {"Kruskal's Algorithm and Union-Find",
         "Builds a minimum spanning tree by choosing low-weight edges that do not create cycles.",
         "Join groups at minimum cost. Skip loops."},
        {"Prim's Algorithm",
         "Builds a minimum spanning tree by repeatedly adding the cheapest edge connecting the current tree to a new "
         "vertex.",
         "Power every district from any starting point."},
        {"Kahn's Topological Sort", "Produces an order of tasks that respects all directed dependencies.",
         "Choose tasks with no pending prerequisites."},
        {"Bipartite Checking using BFS",
         "Checks whether vertices can be divided into two groups so that adjacent vertices are in different groups.",
         "Give neighbours opposite teams."},
        {"DFS Discovery and Low-Link Values",
         "Finds bridges and articulation points whose removal disconnects parts of a graph.",
         "Find the districts and streets that split the map."},
        {"Edmonds-Karp Algorithm",
         "Finds the maximum possible flow through a network using BFS to find augmenting paths.",
         "Send as much as possible from 0 to 5."}};
    auto card = cards[mission];
    DrawPanel(886, 115, 355, 482, "FIELD NOTES");
    int size = 22;
    while (size > 15 && MeasureUIText(card.name, float(size)) > 310)
        --size;
    DrawUIText(card.name, 908, 163, size, Gold);
    FitParagraph(card.explanation, 906, 188, 318, 94, 20, TextMain);
    DrawUIText("OBJECTIVE", 906, 284, 18, Gold);
    FitParagraph(card.goal, 906, 307, 319, 46, 20, TextMain);
    DrawLine(908, 355, 1218, 355, PanelLight);
    DrawRectangle(893, 357, 341, 235, Background);
    int y = 362;
    auto line = [&](string t, Color c) {
        FitText(t.c_str(), 906, y, 318, 19, c);
        y += 25;
    };
    if (!mission)
    {
        if (game.cursor < 2)
        {
            line("Adjacency list", Gold);
            for (int i = 0; i < graph.size(); i++)
            {
                string t = to_string(i) + "    /    ";
                for (auto a : graph.neighbors(i))
                    t += to_string(a.to) + "    ";
                line(t, TextMain);
            }
        }
        else if (game.cursor == 2)
        {
            line("Adjacency matrix", Gold);
            auto matrix=graph.matrix();
            for(int i=0;i<graph.size();++i){
                DrawUIText(TextFormat("%d",i),965+49*i,y,20,Blue);
                DrawUIText(TextFormat("%d",i),910,y+30*(i+1),20,Blue);
                for(int j=0;j<graph.size();++j)
                    DrawUIText(TextFormat("%d",matrix[i][j]),965+49*j,y+30*(i+1),20,TextMain);
            }
        }
        else
        {
            line("Edge list", Gold);
            for (auto e : graph.edges())
                line("E" + to_string(e.id) + "       " + to_string(e.from) + "  -  " + to_string(e.to), TextMain);
        }
        return;
    }
    auto chips = [&](string title, const IDs &v) {
        line(title, TextMuted);
        string values;
        for (int i : v)
            values += to_string(i) + "    ";
        line(values.empty() ? "Empty" : values, Blue);
    };
    if (mission == 1)
    {
        if (game.phase < 2)
        {
            chips(game.phase && !game.depth.order.empty() ? "Stack   /   last stop on right"
                                                          : "Queue   /   first out on left",
                  s->frontier);
            chips("Visited", s->order);
        }
        else if (game.phase == 3)
            chips("Loop", game.loop);
        line(game.phase == 0   ? "Nearby first   /   BFS"
             : game.phase == 1 ? "Go deep   /   DFS"
             : game.phase == 2 ? "Separate groups"
                               : "Close the loop",
             Gold);
        if (!game.done())
            FitParagraph(game.next().hint.c_str(), 906, y, 318, 590 - y, 19, TextMuted);
        return;
    }

    string note;
    switch (mission)
    {
    case 2:
    case 3:
        if (mission == 2)
            chips("Settled districts", s->order);
        else
        {
            auto price = [](long long n) { return n == INF ? string("INF") : to_string(n); };
            bool check = !game.done() && game.next().input == Input::Choice && !game.reviewing() &&
                         game.cursor + 1 == game.checkpoints.size();
            line(check                 ? "Extra scan from reachable stops"
                 : game.bellFrame == 0 ? "Start at district 0"
                                       : "Pass " + to_string(s->pass) + "    /    " + s->event,
                 Blue);
            if (check)
            {
                DrawWrapped("A drop after V-1 passes proves a reachable negative cycle. Stable prices rule it out.",
                            910, y, 302, 17, TextMain);
                return;
            }
            string costs;
            for (auto n : s->distance)
                costs += price(n) + "    ";
            line("Costs    " + costs, TextMain);
            if ((game.reviewing() ||
                 (!game.done() && game.next().after.event == "Pass complete" && s->event == "Relax")) &&
                s->edge >= 0 && game.bellFrame > 0)
            {
                auto e = graph.edges()[s->edge];
                auto &old = game.demo.states[game.bellFrame - 1].distance;
                line(TextFormat("E%d    %d to %d    toll %d", e.id, e.from, e.to, e.weight), Gold);
                if (old[e.from] == INF)
                    line("Start is still unreachable.", TextMuted);
                else
                {
                    line(price(old[e.from]) + " + (" + to_string(e.weight) + ") = " + price(old[e.from] + e.weight),
                         TextMain);
                    line(s->event == "Relax" ? "Lower cost: " + price(old[e.to]) + " to " + price(s->distance[e.to])
                                             : "Keep " + price(old[e.to]) + "   /   no lower offer",
                         Teal);
                }
            }
            else if (!game.reviewing() && s->event == "Pass complete")
            {
                string before;
                for (auto n : game.prior)
                    before += price(n) + "    ";
                line("Before    " + before, TextMuted);
            }
            if (game.reviewing())
            {
                DrawWrapped(game.bellFrame ? "Another pass can carry a saving farther."
                                           : "Start at 0. INF means no known route yet.",
                            910, y, 298, 17, TextMuted);
                return;
            }
        }
        if (!s->path.empty())
            chips("Your route", s->path);
        line("Travel cost    " + to_string(game.cost), TextMain);
        note = mission == 2 ? "Numbers on the map are the best costs found so far. Travel adds the street cost to heat."
                            : "A negative toll gives money back. Each move still adds two heat. A cheaper new path "
                              "replaces an old price.";
        break;
    case 4:
    case 5:
        line("Network cost    " + to_string(s->total), TextMain);
        chips("Connected streets", s->selected);
        if (mission == 4 && !game.done())
        {
            auto e = graph.edges()[game.available.front()];
            if (game.candidate >= 0)
                e = graph.edges()[game.candidate];
            line("E" + to_string(e.id) + "     " + to_string(e.from) + " to " + to_string(e.to) + "     cost " +
                     to_string(e.weight),
                 Gold);
            note = "The cheapest remaining street is amber. Join different groups. Skip it if the ends already share a "
                   "group.";
        }
        else if (mission == 5)
        {
            chips("Powered", s->order);
            note = "Amber marks a cheapest route out. Click its label. E is the street number, followed by cost.";
        }
        break;
    case 6:
        chips("Open now", s->frontier);
        chips("Your order", s->order);
        note = "Each arrow is a prerequisite. Double rings show tasks with no unfinished tasks pointing to them.";
        break;
    case 7: {
        IDs a, b;
        for (int i = 0; i < graph.size(); i++)
        {
            if (s->color[i] == 0)
                a.push_back(i);
            if (s->color[i] == 1)
                b.push_back(i);
        }
        chips("Team A", a);
        chips("Team B", b);
        note = "Choose a team for the amber district. Neighbours need different letters.";
        break;
    }
    case 8:
        chips("Critical districts", s->points);
        chips("Bridge streets", s->bridges);
        if (game.removed >= 0 || game.road >= 0)
            line("Test removal   /   " + string(game.removed >= 0 ? "District " : "E") +
                     to_string(max(game.removed, game.road)),
                 Gold);
        note = "Try a location. Dashed streets go offline. Different group numbers mean the remaining map split.";
        break;
    case 9:
        line("Delivered    " + to_string(s->total), TextMain);
        if (!s->path.empty())
            chips("Your route", s->path);
        if (s->bottleneck)
            line(TextFormat("Tightest link    %d to %d", graph.edges()[s->edge].from, graph.edges()[s->edge].to), Gold);
        if (game.done())
        {
            line("Minimum cut    " + to_string(s->cutCapacity), Teal);
            chips("Cut streets", s->selected);
        }
        if (!game.walk.empty() && game.next().input == Input::Vertex)
        {
            int from = game.walk.back();
            for (auto e : graph.edges())
            {
                if (e.from == from && s->flow[e.id] < e.capacity)
                    line(TextFormat("To %d    room for %lld", e.to, e.capacity - s->flow[e.id]), Blue);
                if (e.to == from && s->flow[e.id] > 0)
                    line(TextFormat("Back to %d    %lld reusable", e.from, s->flow[e.id]), TextMuted);
            }
        }
        note = game.done()         ? "The cut matches your shipments. No more supplies can cross."
               : game.walk.empty() ? "Labels show used / capacity. Click 0 to start a route if space remains."
                                   : "Use the fewest streets to 5. Backward moves redirect earlier shipments. Undo "
                                     "changes an unsent route.";
        break;
    }
    if (!note.empty())
        FitParagraph(note.c_str(), 906, y + 2, 318, 593 - y, 19, TextMuted);
}
} // namespace GUI

