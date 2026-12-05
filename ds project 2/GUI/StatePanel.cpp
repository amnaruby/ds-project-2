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
    DrawUIText(label, x, y, 15, TextMuted);
    int cursorX = x + (int)MeasureUIText(label, 15) + 8;

    for (int i = 0; i < (int)ids.size(); ++i)
    {
        char item[16] = {};
        snprintf(item, sizeof(item), "%d ", ids[i]);
        const int itemWidth = (int)MeasureUIText(item, 16);

        if (cursorX + itemWidth > x + width)
        {
            y += 20;
            cursorX = x;
        }

        DrawUIText(item, cursorX, y, 16, TextMain);
        cursorX += itemWidth;
    }
}

} // namespace
void Detailed(const AlgorithmState *s)
{
    DrawPanel(886, 115, 365, 516, showingDemo ? "DEMO STATE" : "YOUR STATE");
    int y = 163;
    auto line = [&](string text, Color c) {
        DrawUIText(text.c_str(), 906, y, 16, c);
        y += 24;
    };
    auto list = [&](string name, const IDs &values) {
        if (!values.empty())
        {
            DrawIDList(name.c_str(), values, 906, y, 330);
            y += 25;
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
    DrawPanel(886, 115, 355, 482, mission ? "FIELD NOTES" : "MAP RECORDS");
    int y = 178;
    auto line = [&](string t, Color c) {
        DrawUIText(t.c_str(), 910, y, 20, c);
        y += 36;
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
            DrawWrapped("Each row lists the neighbours of one district. A street appears at both ends. The number of "
                        "neighbours here is its degree.",
                        910, 433, 298, 19, TextMuted);
        }
        else if (game.cursor == 2)
        {
            line("Adjacency matrix", Gold);
            line("       0     1     2     3     4", Blue);
            auto m = graph.matrix();
            for (int i = 0; i < graph.size(); i++)
            {
                string t = to_string(i) + "     ";
                for (int n : m[i])
                    t += to_string(n) + "     ";
                line(t, TextMain);
            }
            DrawWrapped("A 1 means a direct street. A 0 means no connection.", 910, 459, 295, 19, TextMuted);
        }
        else
        {
            line("Edge list", Gold);
            for (auto e : graph.edges())
                line("E" + to_string(e.id) + "       " + to_string(e.from) + "  -  " + to_string(e.to), TextMain);
            DrawWrapped("Each row is one street between two districts.", 910, 438, 290, 19, TextMuted);
        }
        return;
    }
    auto chips = [&](string title, const IDs &v) {
        line(title, TextMuted);
        int x = 910;
        for (int i : v)
        {
            DrawRectangle(x, y, 40, 40, PanelLight);
            DrawUIText(TextFormat("%d", i), x + 13, y + 7, 21, Blue);
            x += 47;
        }
        y += 63;
    };
    if (mission == 1)
    {
        if (game.phase < 2)
        {
            chips(game.phase ? "Stack   /   last stop on right" : "Queue   /   first out on left", s->frontier);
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
            DrawWrapped(game.next().hint.c_str(), 910, y, 294, 19, TextMuted);
        return;
    }
    line(AlgorithmNames[mission], Gold);
    string note;
    switch (mission)
    {
    case 2:
    case 3:
        if (mission == 2)
            chips("Settled districts", s->order);
        else
        {
            line(game.cursor == 0   ? "Pass 1   /   rebate"
                 : game.cursor == 1 ? "Pass 2   /   compare"
                                    : "Costs stable",
                 Blue);
            auto rebate = graph.edges()[game.decisions.front().item];
            if (game.cursor == 0)
                line(TextFormat("E%d    %d to %d     toll %d", rebate.id, rebate.from, rebate.to, rebate.weight),
                     TextMain);
            else if (game.cursor == 1)
            {
                for (int pass = 0; pass < 2; pass++)
                {
                    string values = "Pass " + to_string(pass + 1) + "     ";
                    for (auto value : game.decisions[pass].after.distance)
                        values += to_string(value) + "   ";
                    line(values, pass ? Blue : TextMain);
                }
            }
            else
                line("No further drops", Teal);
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
            auto e = graph.edges()[game.next().after.edge];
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
        DrawWrapped(note.c_str(), 910, y + 4, 301, 19, TextMuted);
}
} // namespace GUI
