#include "AppState.h"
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

void DrawMapRepresentations()
{
    int y = 198;
    DrawUIText("Adjacency list", 922, y, 16, Gold);
    y += 24;

    for (int vertex = 0; vertex < graph.size(); ++vertex)
    {
        char line[96];
        int used = snprintf(line, sizeof(line), "%d:", vertex);

        for (int index = 0; index < (int)graph.neighbors(vertex).size() && used < 75; ++index)
        {
            used += snprintf(line + used, sizeof(line) - used, " %d", graph.neighbors(vertex)[index].to);
        }

        DrawUIText(line, 922, y, 14, TextMain);
        y += 18;
    }

    y += 7;
    DrawUIText("Adjacency matrix", 922, y, 16, Gold);
    y += 22;
    const auto matrix = graph.matrix();

    for (int row = 0; row < graph.size(); ++row)
    {
        char line[96];
        int used = snprintf(line, sizeof(line), "%d:", row);

        for (int column = 0; column < graph.size() && used < 75; ++column)
        {
            used += snprintf(line + used, sizeof(line) - used, " %d", matrix[row][column]);
        }

        DrawUIText(line, 922, y, 14, TextMain);
        y += 18;
    }
}

void DrawSelectionDetails()
{
    if (selectedVertex >= 0)
    {
        char info[96];
        snprintf(info, sizeof(info), "Selected vertex %d  |  degree %d", selectedVertex, graph.degree(selectedVertex));
        DrawUIText(info, 922, 607, 15, Blue);

        if (mission == 0)
        {
            const auto &neighbours = graph.neighbors(selectedVertex);
            int x = 922;
            DrawUIText("Neighbours:", x, 631, 15, TextMuted);
            x += 100;

            for (int index = 0; index < (int)neighbours.size(); ++index)
            {
                snprintf(info, sizeof(info), "%d ", neighbours[index].to);
                DrawUIText(info, x, 631, 15, TextMain);
                x += (int)MeasureUIText(info, 15);
            }
        }
    }
    else if (selectedEdge >= 0)
    {
        const Edge &edge = graph.edges()[selectedEdge];
        char info[100];
        snprintf(info, sizeof(info), "Street %d: %d -> %d, weight %d, cap %d",
                 edge.id, edge.from, edge.to, edge.weight, edge.capacity);
        DrawUIText(info, 922, 611, 14, Blue);
    }
    else
    {
        DrawUIText("Click a vertex or street to inspect it.", 922, 610, 14, TextMuted);
    }
}
}

void DrawStatePanel(const AlgorithmState *state)
{
    DrawPanel(900, 155, 340, 525, "ALGORITHM STATE");
    BeginScissorMode(900, 192, 340, 488);

    if (!state && mission == 0)
    {
        DrawMapRepresentations();
    }
    else if (!state)
    {
        DrawWrapped("Press Run to compute the mission, or Step to reveal the first recorded state.", 922, 195, 294, 17, TextMuted);
    }
    else
    {
        DrawUIText(state->event.c_str(), 922, 198, 20, TextMain);

        char value[96];
        snprintf(value, sizeof(value), "Step %d / %d", stateIndex + 1, (int)result.states.size());
        DrawUIText(value, 922, 228, 16, TextMuted);

        if (state->vertex >= 0)
        {
            snprintf(value, sizeof(value), "Current vertex: %d", state->vertex);
            DrawUIText(value, 922, 260, 16, Gold);
        }

        if (state->edge >= 0)
        {
            snprintf(value, sizeof(value), "Current edge: %d", state->edge);
            DrawUIText(value, 922, 283, 16, Gold);
        }

        int y = 322;

        if (!state->frontier.empty())
        {
            DrawIDList("Frontier", state->frontier, 922, y);
            y += 29;
        }

        if (!state->order.empty())
        {
            DrawIDList("Order", state->order, 922, y);
            y += 29;
        }

        if (!state->selected.empty())
        {
            DrawIDList("Accepted edges", state->selected, 922, y);
            y += 29;
        }

        if (!state->path.empty())
        {
            DrawIDList("Path", state->path, 922, y);
            y += 29;
        }

        if (!state->distance.empty())
        {
            DrawUIText("Distances", 922, y, 15, TextMuted);
            y += 21;

            for (int index = 0; index < (int)state->distance.size(); ++index)
            {
                if (state->distance[index] >= INF)
                {
                    snprintf(value, sizeof(value), "%d: inf", index);
                }
                else
                {
                    snprintf(value, sizeof(value), "%d: %lld", index, state->distance[index]);
                }

                DrawUIText(value, 922 + (index % 3) * 96, y + (index / 3) * 20, 15, TextMain);
            }

            y += ((int)state->distance.size() + 2) / 3 * 20 + 7;
        }

        if (!state->color.empty())
        {
            DrawIDList("Colours", state->color, 922, y);
            y += 29;
        }

        if (!state->bridges.empty())
        {
            DrawIDList("Bridge IDs", state->bridges, 922, y);
            y += 29;
        }

        if (!state->points.empty())
        {
            DrawIDList("Cut vertices", state->points, 922, y);
            y += 29;
        }

        if (!state->flow.empty())
        {
            snprintf(value, sizeof(value), "Flow value: %lld", state->total);
            DrawUIText(value, 922, y, 16, Green);
        }
    }

    DrawLine(922, 590, 1218, 590, PanelLight);
    DrawSelectionDetails();

    if (mission == 2 || mission == 3)
    {
        char heatText[64];
        int budget = 11;

        if (mission == 2)
        {
            budget = 13;
        }

        snprintf(heatText, sizeof(heatText), "Heat %d / %d   Mistakes %d", heat, budget, mistakes);
        DrawUIText(heatText, 922, 650, 15, Gold);
    }
    else
    {
        char mistakeText[48];
        snprintf(mistakeText, sizeof(mistakeText), "Mistakes %d", mistakes);
        DrawUIText(mistakeText, 922, 650, 15, TextMuted);
    }

    EndScissorMode();
}
}

