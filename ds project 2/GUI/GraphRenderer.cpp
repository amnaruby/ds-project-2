#include "AppState.h"
#include "Map.h"
#include <algorithm>
#include <cmath>
using namespace std;
namespace GUI
{
static bool has(const IDs &v, int x)
{
    return find(v.begin(), v.end(), x) != v.end();
}
Vector2 node(int i)
{
    const float x[] = {127, 343, 343, 603, 603, 780}, y[] = {338, 220, 444, 220, 444, 338};
    if (graph.size() == 5 && i > 0)
        return {x[i] + 62, y[i]};
    return {x[i], y[i]};
}
Vector2 badge(int id)
{
    auto e = graph.edges()[id];
    auto a = node(e.from), b = node(e.to);
    float t = (a.y != b.y && a.x != b.x && e.from > 0 && e.to != 5) ? .30f : .5f;
    Vector2 centre{a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t};
    if (a.x == b.x)
        centre.x += a.x < 500 ? -62.f : 62.f;
    else
        centre.y += (a.x != b.x && a.y != b.y && e.from > 0 && e.to != 5 ? a.y > b.y : a.y + b.y > 676) ? 38.f : -38.f;
    return centre;
}
void SelectGraphItem()
{
    selectedEdge = selectedVertex = -1;
    for (auto v : graph.vertices())
    {
        auto p = node(v.id);
        if (Clicked({p.x - 36, p.y - 36, 72, 72}))
        {
            selectedVertex = v.id;
            return;
        }
    }
    for (auto e : graph.edges())
    {
        auto p = badge(e.id);
        if (Clicked({p.x - 34, p.y - 21, 68, 42}))
        {
            selectedEdge = e.id;
            return;
        }
    }
}
// Small wayfinding symbols stay inside the checkpoint and clear of the ID.
static void waypoint(int x, int y, bool airport, Color ink)
{
    if (airport)
    {
        DrawRectangle(x - 1, y - 9, 3, 18, ink);
        DrawTriangle({float(x), float(y - 6)}, {float(x - 8), float(y + 3)}, {float(x + 8), float(y + 3)}, ink);
        DrawRectangle(x - 4, y + 6, 9, 2, ink);
    }
    else
    {
        DrawRectangleLinesEx({float(x - 8), float(y - 8), 17, 17}, 2, ink);
        DrawCircleLines(x, y, 5, ink);
        DrawRectangle(x - 1, y - 4, 2, 9, ink);
        DrawRectangle(x - 4, y - 1, 9, 2, ink);
    }
}
void DrawGraph(const AlgorithmState *s)
{
    // Transitions use the previous snapshot only for drawing. Input remains live.
    float progress = clamp(float(GetTime() - actionTime) / .85f, 0.f, 1.f);
    float ease = 1 - (1 - progress) * (1 - progress);
    bool play = !showingDemo && !game.done();
    auto type = play ? game.next().input : Input::Choice;
    int reveal = play && game.help == 3 ? game.suggestion() : -1;
    struct Sign
    {
        Vector2 point;
        Color color;
        string text;
        bool active;
    };
    vector<Sign> signs;
    for (auto e : graph.edges())
    {
        auto a = node(e.from), b = node(e.to), p = badge(e.id);
        float dx = b.x - a.x, dy = b.y - a.y, len = hypotf(dx, dy);
        dx /= len;
        dy /= len;
        bool used = has(s->selected, e.id) || has(s->bridges, e.id);
        for (size_t j = 1; j < s->path.size(); j++)
            if ((s->path[j - 1] == e.from && s->path[j] == e.to) || (s->path[j - 1] == e.to && s->path[j] == e.from))
                used = true;
        bool active = (mission == 4 && play && type == Input::Edge && has(game.available, e.id)) ||
                      (mission == 5 && play && has(game.available, e.id)) ||
                      (e.id == s->edge && (!play || mission != 5)) || (type == Input::Edge && reveal == e.id);
        bool off = play && (game.removed == e.from || game.removed == e.to || game.road == e.id);
        bool conflict = play && mission == 7 && game.wrong &&
                        ((game.next().item == e.from && s->color[e.to] == game.bad) ||
                         (game.next().item == e.to && s->color[e.from] == game.bad));
        Color c = off || conflict ? Red : active ? Gold : used ? Teal : Blue;
        if (off || conflict)
        {
            for (int k = 0; k < len; k += 20)
                DrawLineEx({a.x + k * dx, a.y + k * dy}, {a.x + (k + 9) * dx, a.y + (k + 9) * dy}, 2, c);
        }
        else if (used || active)
            DrawLineEx(a, b, 5.f, c);
        if (progress < 1)
        {
            bool connected = has(s->selected, e.id) && !has(beforeAction.selected, e.id);
            bool scanned =
                mission == 1 && has(s->frontier, e.to) && !has(beforeAction.frontier, e.to) && e.from == chosen;
            bool scanBack =
                mission == 1 && has(s->frontier, e.from) && !has(beforeAction.frontier, e.from) && e.to == chosen;
            bool price = (mission == 2 || mission == 3) && !s->parentEdge.empty() && s->parentEdge[e.to] == e.id &&
                         beforeAction.distance.size() == s->distance.size() &&
                         s->distance[e.to] != beforeAction.distance[e.to];
            bool returning = mission == 1 && game.phase == 1 &&
                             ((chosen == e.from && s->vertex == e.to) || (chosen == e.to && s->vertex == e.from));
            bool shipped = mission == 9 && s->flow.size() == graph.edges().size() &&
                           beforeAction.flow.size() == s->flow.size() && s->flow[e.id] != beforeAction.flow[e.id];
            if (connected || scanned || scanBack || price || returning || shipped)
            {
                bool reverse = scanBack || (returning && chosen == e.to) ||
                               (shipped && s->flow[e.id] < beforeAction.flow[e.id]) ||
                               (mission == 5 && s->vertex == e.from);
                Vector2 start = reverse ? b : a, end = reverse ? a : b;
                float t = ease;
                if (shipped && !showingDemo && !game.shipments.empty())
                {
                    auto &route = game.shipments.back();
                    for (size_t i = 1; i < route.size(); i++)
                        if (route[i - 1] == (reverse ? e.to : e.from) && route[i] == (reverse ? e.from : e.to))
                            t = clamp(progress * float(route.size() - 1) - float(i - 1), 0.f, 1.f);
                }
                Vector2 tip{start.x + (end.x - start.x) * t, start.y + (end.y - start.y) * t};
                DrawLineEx(start, tip, 6, Fade(Gold, 1.f - progress * .65f));
                DrawCircleV(tip, 8, Gold);
            }
            if (off)
                DrawLineEx(a, b, 5, Fade(Red, 1 - ease));
        }
        if (e.directed)
        {
            if (!active && !used && !off)
                c = TextMain;
            Vector2 tip{b.x - dx * 43, b.y - dy * 43};
            for (int sign : {-1, 1})
                DrawLineEx(tip, {tip.x - 14 * dx + sign * 8 * dy, tip.y - 14 * dy - sign * 8 * dx}, 4, c);
        }
        if ((mission >= 2 && mission <= 5) || mission >= 8 || details || showingDemo)
        {
            string t = "E" + to_string(e.id);
            if (mission >= 2 && mission <= 5)
                t += " / " + to_string(e.weight);
            if (mission == 9)
                t = to_string(s->flow.empty() ? 0 : s->flow[e.id]) + " / " + to_string(e.capacity);
            if (off)
                t = "E" + to_string(e.id) + " off";
            if (active && type == Input::Edge)
                t = ">" + t;
            if (play && type == Input::Edge && game.bad == e.id)
                c = Red;
            if (type == Input::Edge && CheckCollisionPointRec(GetMousePosition(), {p.x - 33, p.y - 15, 66, 30}))
                c = TextMain;
            signs.push_back({p, c, t, active});
        }
    }
    for (auto v : graph.vertices())
    {
        int i = v.id;
        auto p = node(i);
        int x = int(p.x), y = int(p.y);
        bool ready = play && ((mission == 1 && has(game.available, i)) || (mission == 6 && has(s->frontier, i)));
        bool current =
            (s->vertex == i && type != Input::Group) || (play && type == Input::Group && game.next().item == i);
        bool wrong = play && game.wrong && game.bad == i && type != Input::Group && type != Input::Choice &&
                     type != Input::Dispatch && type != Input::Edge;
        bool seen = has(s->order, i) || has(s->points, i) || has(s->path, i);
        bool lit = play && type != Input::Group && type != Input::Choice && type != Input::Dispatch &&
                   type != Input::Edge && reveal == i;
        Color rim = wrong || (play && game.removed == i) ? Red
                    : lit || current                     ? Gold
                    : ready                              ? Lavender
                    : seen                               ? Teal
                                                         : TextMuted;
        bool priceChange = !s->distance.empty() && beforeAction.distance.size() == s->distance.size() &&
                           s->distance[i] != beforeAction.distance[i];
        bool assigned =
            !s->color.empty() && beforeAction.color.size() == s->color.size() && beforeAction.color[i] != s->color[i];
        if (progress < 1 &&
            (priceChange || assigned || current || ready && !has(beforeAction.frontier, i) || game.removed == i))
            DrawRing(p, 39 + ease * 19, 43 + ease * 19, 0, 360, 60, Fade(game.removed == i ? Red : Gold, 1 - progress));
        DrawCircle(x, y, 38, Background);
        DrawRectangleRounded({p.x - 28, p.y - 23, 56, 52}, .32f, 5, Map::colors.curb);
        DrawRectangleRounded({p.x - 28, p.y - 27, 56, 52}, .32f, 5, lit ? Gold : Panel);
        DrawRing(p, 31, ready || current || lit ? 35.f : 33.f, 0, 360, 64, rim);
        if (ready || lit || CheckCollisionPointCircle(GetMousePosition(), p, 35))
            DrawRing(p, 38, 40, 0, 360, 64, lit ? Gold : Blue);

        string tag = wrong                         ? "RETRY"
                     : (play && game.removed == i) ? "OFF"
                     : lit                         ? "NEXT"
                     : ready                       ? "OPEN"
                     : current                     ? "HERE"
                     : seen                        ? "VISITED"
                                                   : "";
        if (!s->color.empty() && s->color[i] >= 0)
            tag = s->color[i] ? "TEAM B" : "TEAM A";
        if ((mission == 2 || mission == 3) && !s->distance.empty())
            tag = s->distance[i] == INF ? "?" : "Cost " + to_string(s->distance[i]);
        if (!s->component.empty() && (mission == 4 || mission == 1 && game.phase == 3))
            tag = "Group " + to_string(s->component[i] + 1);
        if (mission == 8 && play && !game.groups.empty() && game.removed != i)
            tag = "Group " + to_string(game.groups[i] + 1);
        if (mission == 6)
            tag = string(taskNames[i]) + (ready ? "  /  OPEN" : seen ? "  /  DONE" : "  /  WAIT");
        if (mission == 9 && play && has(s->path, i))
            tag = i == s->path.back() ? "HERE" : "ROUTE";
        if (priceChange && progress < .65f && (mission == 2 || mission == 3))
            tag = (beforeAction.distance[i] == INF ? string("?") : to_string(beforeAction.distance[i])) + " to " +
                  to_string(s->distance[i]);
        if (wrong)
            tag = "RETRY";
        if (lit)
            tag = "NEXT";
        if (!tag.empty())
        {
            int w = int(MeasureUIText(tag.c_str(), 18));
            int labelX = clamp(x-w/2, 46, 857-w);
            int top = (i == 1 || i == 3) ? y - 62 : y + 42;
            DrawRectangleRounded({float(labelX - 5), float(top - 1), float(w + 10), 23}, .25f, 5, Background);
            DrawUIText(tag.c_str(), labelX, top, 18, rim);
        }
        if (mission != 6 &&
            (i == 0 || i == graph.size() - 1 && mission != 0 && mission != 4 && mission != 5 && mission != 6))
        {
            waypoint(x + 18, y, i != 0, lit ? Background : Gold);
            int tx = i && graph.size() == 5 ? x + 44 : x - 31, ty = i && graph.size() == 5 ? y - 9 : y - 62;
            DrawRectangle(tx - 4, ty - 1, i ? 93 : 67, 22, Background);
            DrawUIText(i ? "AIRFIELD" : "VAULT", tx, ty, 17, TextMain);
        }
    }
    Map::character();
    // Numbers stay readable even when the courier crosses a checkpoint.
    for (auto v : graph.vertices())
    {
        auto p = node(v.id);
        bool lit = play && type != Input::Group && type != Input::Choice && type != Input::Dispatch &&
                   type != Input::Edge && reveal == v.id;
        DrawUIText(TextFormat("%d", v.id), int(p.x - MeasureUIText(TextFormat("%d", v.id), 28) / 2), int(p.y) - 15, 28,
                   lit ? Background : TextMain);
    }
    for (const auto &sign : signs)
    {
        auto p = sign.point;
        Rectangle box{p.x - 33, p.y - 15, 66, 30};
        DrawRectangleRounded(box, .32f, 6, Background);
        DrawRectangleRoundedLinesEx(box, .32f, 6, sign.active ? 3.f : 1.f, sign.color);
        int size = 18;
        while (size > 13 && MeasureUIText(sign.text.c_str(), float(size)) > 60)
            --size;
        DrawUIText(sign.text.c_str(), int(p.x - MeasureUIText(sign.text.c_str(), float(size)) / 2),
                   int(p.y - size / 2 - 1), size, TextMain);
    }
}
} // namespace GUI

