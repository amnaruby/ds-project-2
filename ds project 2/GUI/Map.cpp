#include "Map.h"
#include <algorithm>
#include <cmath>
#include <deque>
#include <string>
namespace GUI::Map
{
namespace
{
Texture2D sheet{};
int stop = 0;
std::deque<int> pending;
float travelled = 0;
bool left = false;
int vertical = 0;
float stride = 0;
double phaseStart = 0;
constexpr int cell = 64;
} // namespace
bool ready()
{
    return sheet.id != 0;
}
void load()
{
    // The supplied poster has a flat grey-green matte and uneven column spacing.
    // Extract only the white-shirt idle and walk strips, aligned at the feet.
    std::string path = "data/crew-poster.png";
    if (!FileExists(path.c_str()))
        path = std::string(GetApplicationDirectory()) + "../../" + path;
    Image poster = LoadImage(path.c_str());
    if (!poster.data)
        return;
    if (poster.width != 736 || poster.height != 3435)
    {
        UnloadImage(poster);
        return;
    }
    Image atlas = GenImageColor(cell * 8, cell * 2, BLANK);
    const int centres[] = {134, 212, 290, 368, 446, 524, 602, 680};
    for (int row = 0; row < 2; ++row)
    {
        int base = row ? 1741 : 1556;
        for (int f = 0; f < (row ? 8 : 7); ++f)
            for (int y = 0; y < cell; ++y)
                for (int x = 0; x < cell; ++x)
                {
                    Color c = GetImageColor(poster, centres[f] + x - 32, base - 62 + y);
                    int dr = int(c.r) - 94, dg = int(c.g) - 110, db = int(c.b) - 100;
                    if (dr * dr + dg * dg + db * db > 1250)
                        ImageDrawPixel(&atlas, f * cell + x, row * cell + y, c);
                }
    }
    sheet = LoadTextureFromImage(atlas);
    if (ready())
        SetTextureFilter(sheet, TEXTURE_FILTER_POINT);
    UnloadImage(atlas);
    UnloadImage(poster);
}
void unload()
{
    if (ready())
        UnloadTexture(sheet);
    sheet = {};
}
void reset(int start)
{
    phaseStart = GetTime();
    stop = start;
    pending.clear();
    travelled = 0;
    left = false;
    vertical = 0;
    stride = 0;
}

// This queue is purely visual. No additional player moves, heat or elapsed-time rules.
static void travel(int target, bool tree = false)
{
    int from = pending.empty() ? stop : pending.back();
    if (from == target || target < 0 || target >= graph.size())
        return;
    IDs parent(graph.size(), -1), queue{from};
    parent[from] = from;
    for (size_t i = 0; i < queue.size(); ++i)
    {
        int u = queue[i];
        for (auto a : graph.neighbors(u))
        {
            if (tree &&
                std::find(game.player.selected.begin(), game.player.selected.end(), a.id) == game.player.selected.end())
                continue;
            if (parent[a.to] < 0)
            {
                parent[a.to] = u;
                queue.push_back(a.to);
            }
        }
    }
    if (parent[target] < 0)
        return;
    IDs path;
    for (int v = target; v != from; v = parent[v])
        path.push_back(v);
    pending.insert(pending.end(), path.rbegin(), path.rend());
}
void accepted(Input input, int x, int phase, int edge)
{
    if (input == Input::Start)
    {
        reset(x);
        return;
    }
    if (input == Input::Route)
    {
        if (game.route.size() == 2)
            reset(game.route.front());
        travel(x);
        return;
    }
    if (mission == 9 && input == Input::Vertex)
    {
        // The validated residual path can legitimately traverse an edge backwards.
        if (game.walk.size() == 1)
            reset(x);
        else
            pending.push_back(x);
    }
    else if (mission == 1)
    {
        if (phase == 2)
            return;
        if (x == 0 && phase == 1 && game.depth.order.size() == 1)
            reset();
        else
            travel(x);
    }
    else if (mission == 2 && input == Input::Vertex)
    {
        travel(x);
    }
    else if (mission == 5 && input == Input::Edge)
        travel(game.view.vertex, true);
    else if (mission == 4 && input == Input::Choice && x == 1 && edge >= 0)
    {
        auto e = graph.edges()[edge];
        int from = pending.empty() ? stop : pending.back();
        travel(from == e.to ? e.from : e.to, true);
    }
}
// Decoration stays on the unused verges of both campaign layouts.
static void tree(int x, int y, int scale)
{
    const auto &p = colors;
    auto block = [&](int dx, int dy, int w, int h, Color c) {
        DrawRectangle(x + dx * scale, y + dy * scale, w * scale, h * scale, c);
    };
    block(-4, 4, 11, 2, p.shadow);
    block(-1, 1, 2, 5, p.border);
    block(-5, -4, 10, 7, p.pine);
    block(-3, -6, 6, 10, p.pine);
    block(-4, -5, 7, 6, p.leaf);
    block(-3, -6, 5, 2, p.sun);
    block(-5, -3, 3, 2, p.sun);
    block(1, 0, 3, 2, p.grass);
}
static void house(int x, int y)
{
    const auto &p = colors;
    DrawRectangle(x + 4, y + 6, 48, 38, p.shadow);
    DrawRectangle(x, y, 46, 40, p.border);
    DrawRectangle(x + 3, y + 20, 40, 17, p.wall);
    DrawRectangle(x + 18, y + 25, 10, 15, p.border);
    for (int k : {6, 32})
    {
        DrawRectangle(x + k, y + 25, 8, 9, p.asphalt);
        DrawRectangle(x + k, y + 25, 6, 3, p.shirt);
    }
    for (int k = 0; k < 5; k++)
        DrawRectangle(x - 2 + k * 2, y + 16 - k * 4, 50 - k * 4, 5, k == 4 ? p.roof : p.brick);
    DrawRectangle(x + 30, y - 4, 6, 10, p.asphalt);
    DrawRectangle(x + 29, y - 5, 8, 3, p.curb);
}
static void scenery()
{
    for (int x : {65, 162, 211, 813, 844})
    {
        tree(x, 181 + x % 18, 2);
        tree(x, 477 - x % 21, 2);
    }
    house(91, 186);
    house(754, 184);
    house(103, 440);
    tree(82, 219, 2);
    tree(150, 214, 3);
    tree(78, 462, 3);
    tree(731, 208, 2);
    tree(817, 230, 3);
    tree(830, 424, 2);
    for (int x : {61, 178, 748, 806})
    {
        tree(x, 245, 1);
        tree(x + 5, 409, 1);
    }
}
void terrain()
{
    auto &p = colors;
    DrawRectangleRec(bounds, p.grass);
    // Fixed integer pattern keeps the turf still without touching gameplay randomness.
    unsigned seed = 347;
    auto next = [&]() {
        seed = 1664525u * seed + 1013904223u;
        return seed >> 8;
    };
    for (int i = 0; i < 1350; i++)
    {
        int x = 40 + int(next() % 410) * 2, y = 154 + int(next() % 179) * 2;
        DrawRectangle(x, y, 6, 2, p.shade);
        if (i % 4 == 0)
        {
            DrawRectangle(x + 2, y - 4, 2, 4, p.blade);
            DrawRectangle(x + 6, y - 2, 2, 2, p.blade);
        }
    }
    scenery();
    // Draw each layer across the whole graph before the next so angled joins merge.
    auto layer = [](float width, Color c) {
        for (auto e : graph.edges())
            DrawLineEx(node(e.from), node(e.to), width, c);
        for (auto v : graph.vertices())
            DrawCircleV(node(v.id), width / 2 + 16, c);
    };
    layer(46, p.border);
    layer(42, p.curb);
    layer(34, p.asphalt);
    // A crossing without a shared vertex is a bridge, never a turn.
    auto cross = [](Vector2 a, Vector2 b) { return a.x * b.y - a.y * b.x; };
    for (auto e : graph.edges())
        for (auto other : graph.edges())
        {
            if (e.id <= other.id)
                continue;
            Vector2 a = node(e.from), b = node(e.to), c = node(other.from), d = node(other.to);
            Vector2 r{b.x - a.x, b.y - a.y}, s{d.x - c.x, d.y - c.y}, delta{c.x - a.x, c.y - a.y};
            float den = cross(r, s);
            if (std::abs(den) < .01f)
                continue;
            float t = cross(delta, s) / den, u = cross(delta, r) / den;
            if (t <= 0 || t >= 1 || u <= 0 || u >= 1)
                continue;
            float span = 39 / std::hypot(r.x, r.y);
            auto point = [&](float f) { return Vector2{a.x + r.x * f, a.y + r.y * f}; };
            auto start = point(t - span), end = point(t + span);
            DrawLineEx(start, end, 54, p.border);
            DrawLineEx(start, end, 44, p.curb);
            DrawLineEx(start, end, 34, p.asphalt);
        }
    for (auto e : graph.edges())
    {
        Vector2 a = node(e.from), b = node(e.to);
        float len = std::hypot(b.x - a.x, b.y - a.y);
        auto at = [&](float d) { return Vector2{a.x + (b.x - a.x) * d / len, a.y + (b.y - a.y) * d / len}; };
        for (float d = 46; d + 10 < len - 40; d += 23)
            DrawLineEx(at(d), at(d + 10), 2, p.stripe);
    }
}
int destination()
{
    return pending.empty() ? stop : pending.back();
}
bool moving()
{
    return !pending.empty();
}
// Original pixel poses for the two directions missing from the side-view poster.
static void verticalPose(int x, int y, int step, bool back)
{
    auto &p = colors;
    auto block = [&](int dx, int dy, int w, int h, Color c) { DrawRectangle(x + dx * 2, y + dy * 2, w * 2, h * 2, c); };
    block(-3, -12, 6, 7, p.ink);
    for (int side : {-1, 1})
    {
        int leg = side < 0 ? -3 : 0;
        int lift = step == side ? 1 : 0;
        block(leg, -6, 3, 6 - lift, p.ink);
        block(leg + 1, -6, 2, 4 - lift, p.denim);
        block(side < 0 ? -4 : 3, -11 + lift, 1, 4, p.shirt);
        block(side < 0 ? -4 : 3, -7 + lift, 1, 2, p.skin);
    }
    block(-3, -12, 6, 5, p.shirt);
    block(-2, -12, 1, 5, p.denim);
    block(1, -12, 1, 5, p.denim);
    block(-3, -17, 6, 5, p.ink);
    block(-2, -15, 4, 3, p.skin);
    if (back)
        block(-3, -16, 6, 3, p.ink);
    else
    {
        block(-2, -14, 1, 1, p.ink);
        block(1, -14, 1, 1, p.ink);
        block(-1, -12, 2, 1, p.leaf);
    }
    block(-3, -18, 5, 1, p.ink);
    block(-3, -17, 4, 1, p.denim);
}
void character()
{
    if (showingDemo || !ready())
        return;
    Vector2 pos = node(stop);
    float arrival = std::min(1.f,float(GetTime()-phaseStart)*4);
    if(arrival<1) DrawRing(pos,39+10*arrival,41+10*arrival,0,360,40,Fade(Gold,1-arrival));
    float offset = -22;
    bool walking = !pending.empty();
    if (walking)
    {
        Vector2 dest = node(pending.front());
        float dx = dest.x - pos.x, dy = dest.y - pos.y, length = std::hypot(dx, dy);
        vertical = dx == 0 ? (dy < 0 ? -1 : 1) : 0;
        if (dx != 0)
            left = dx < 0;
        float speed = pending.size() > 1 ? 420.f : 230.f;
        float advance = std::min(std::min(GetFrameTime(), .05f) * speed, length - travelled);
        travelled += advance;
        stride += advance;
        float t = std::min(1.f, travelled / length);
        // Ease the first and last steps without slowing a continuous route.
        float smooth = t * t * (3 - 2 * t);
        t = .6f * t + .4f * smooth;
        pos.x += dx * t;
        pos.y += dy * t;
        offset *= std::max(0.f, 1 - std::min(t, 1 - t) * length / 38);
        if (t >= 1)
        {
            stop = pending.front();
            pending.pop_front();
            travelled = 0;
        }
    }
    int frame = walking ? int(stride / 22) % 8 : int(GetTime() * 5) % 7;
    float x = std::round(pos.x + offset), y = std::round(pos.y + 10);
    DrawEllipse(int(x), int(y), 10, 4, colors.shadow);
    if (vertical)
    {
        verticalPose(int(x), int(y), walking ? (frame < 4 ? -1 : 1) : 0, vertical < 0);
        return;
    }
    DrawTexturePro(sheet, {float(frame * cell), walking ? 64.f : 0.f, left ? -64.f : 64.f, 64},
                   {x - 20, y - 39, 40, 40}, {}, 0, WHITE);
}
} // namespace GUI::Map

