#include "AppState.h"
#include <cmath>
#include <cstdio>
#include <iostream>

using namespace std;

namespace GUI
{
namespace
{
const float GraphScale = 1.05f;
const float GraphLeft = 105.0f;
const float GraphTop = 188.0f;

float VertexX(int vertexId)
{
    return GraphLeft + graph.vertices()[vertexId].x * GraphScale;
}

float VertexY(int vertexId)
{
    return GraphTop + graph.vertices()[vertexId].y * GraphScale;
}

bool HasID(const IDs &ids, int id)
{
    for (int i = 0; i < (int)ids.size(); ++i)
    {
        if (ids[i] == id)
        {
            return true;
        }
    }

    return false;
}

float SegmentDistanceSquared(float px, float py, float ax, float ay, float bx, float by)
{
    const float dx = bx - ax;
    const float dy = by - ay;
    const float length = dx * dx + dy * dy;
    float amount = 0;

    if (length > 0)
    {
        amount = ((px - ax) * dx + (py - ay) * dy) / length;
    }

    if (amount < 0)
    {
        amount = 0;
    }

    if (amount > 1)
    {
        amount = 1;
    }

    const float offsetX = px - (ax + amount * dx);
    const float offsetY = py - (ay + amount * dy);
    return offsetX * offsetX + offsetY * offsetY;
}
}

void DrawGraph(const AlgorithmState *state)
{
    for (const Edge &edge : graph.edges())
    {
        const float startX = VertexX(edge.from);
        const float startY = VertexY(edge.from);
        const float endX = VertexX(edge.to);
        const float endY = VertexY(edge.to);
        const bool current = state && state->edge == edge.id;
        const bool accepted = state && HasID(state->selected, edge.id);
        const bool selected = selectedEdge == edge.id;
        Color edgeColor = {99, 115, 130, 255};

        if (current || selected)
        {
            edgeColor = Gold;
        }

        if (accepted)
        {
            edgeColor = Green;
        }

        DrawLine((int)startX, (int)startY, (int)endX, (int)endY, edgeColor);

        if (current || accepted || selected)
        {
            const float dx = endX - startX;
            const float dy = endY - startY;
            const float length = sqrt(dx * dx + dy * dy);

            if (length > 0)
            {
                const int offsetX = (int)(-dy / length * 2);
                const int offsetY = (int)(dx / length * 2);
                DrawLine((int)startX + offsetX, (int)startY + offsetY,
                         (int)endX + offsetX, (int)endY + offsetY, edgeColor);
                DrawLine((int)startX - offsetX, (int)startY - offsetY,
                         (int)endX - offsetX, (int)endY - offsetY, edgeColor);
            }
        }

        if (edge.directed)
        {
            const float dx = endX - startX;
            const float dy = endY - startY;
            const float length = sqrt(dx * dx + dy * dy);

            if (length > 0)
            {
                const float unitX = dx / length;
                const float unitY = dy / length;
                const float middleX = (startX + endX) * 0.5f;
                const float middleY = (startY + endY) * 0.5f;

                DrawLine((int)middleX, (int)middleY,
                         (int)(middleX - unitX * 13 - unitY * 6),
                         (int)(middleY - unitY * 13 + unitX * 6), edgeColor);
                DrawLine((int)middleX, (int)middleY,
                         (int)(middleX - unitX * 13 + unitY * 6),
                         (int)(middleY - unitY * 13 - unitX * 6), edgeColor);
            }
        }

        char label[32];

        if (mission == 9)
        {
            snprintf(label, sizeof(label), "%d", edge.capacity);
        }
        else
        {
            snprintf(label, sizeof(label), "%d", edge.weight);
        }

        const int middleX = (int)((startX + endX) * 0.5f);
        const int middleY = (int)((startY + endY) * 0.5f);
        DrawRectangle(middleX - 14, middleY - 11, 28, 20, Background);
        DrawUIText(label, middleX - 12, middleY - 9, 16, TextMain);
    }

    for (const Vertex &vertex : graph.vertices())
    {
        const float x = VertexX(vertex.id);
        const float y = VertexY(vertex.id);
        const bool current = state && state->vertex == vertex.id;
        const bool selected = selectedVertex == vertex.id;
        const bool accepted = state && HasID(state->points, vertex.id);
        Color fill = PanelLight;

        if (selected)
        {
            fill = Blue;
        }

        if (current)
        {
            fill = Gold;
        }

        if (accepted)
        {
            fill = Green;
        }

        DrawCircle((int)x, (int)y, 27, fill);
        Color outline = TextMuted;

        if (accepted || current || selected)
        {
            outline = TextMain;
        }

        DrawCircleLines((int)x, (int)y, 28, outline);

        const char *label = vertex.label.c_str();
        const int labelWidth = (int)MeasureUIText(label, 17);
        DrawUIText(label, (int)x - labelWidth / 2, (int)y - 8, 17, TextMain);
    }
}

void SelectGraphItem()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        return;
    }

    const float mouseX = (float)GetMouseX();
    const float mouseY = (float)GetMouseY();

    for (const Vertex &vertex : graph.vertices())
    {
        const float dx = mouseX - VertexX(vertex.id);
        const float dy = mouseY - VertexY(vertex.id);

        if (dx * dx + dy * dy <= 31 * 31)
        {
            if (mission == 0 && vertex.id != 1)
            {
                ++mistakes;
            }

            selectedVertex = vertex.id;
            selectedEdge = -1;
            return;
        }
    }

    for (const Edge &edge : graph.edges())
    {
        const float distance = SegmentDistanceSquared(
            mouseX, mouseY,
            VertexX(edge.from), VertexY(edge.from),
            VertexX(edge.to), VertexY(edge.to));

        if (distance <= 12 * 12)
        {
            selectedEdge = edge.id;
            selectedVertex = -1;
            return;
        }
    }
}
}

