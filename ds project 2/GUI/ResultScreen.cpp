#include "../backend/ReferenceGraphs.h"
#include "AppState.h"
#include <cmath>
namespace GUI
{
using namespace std;
static string list(const IDs &ids, string divider = "  ")
{
    string out;
    for (int id : ids)
    {
        if (!out.empty())
            out += divider;
        out += to_string(id);
    }
    return out;
}
static string actual()
{
    switch (mission)
    {
    case 0:
        return "4 of 4 records restored. You checked street counts, neighbours and direct links.";
    case 1:
        return "BFS " + list(game.breadth.order) + "   |   DFS " + list(game.depth.order) + "   |   Loop " +
               list(game.loop, " - ");
    case 4:
    case 5:
        return "Streets " + list(game.player.selected) + "   |   Total cost " + to_string(game.player.total);
    case 6:
        return list(game.player.order, "  >  ") + "     All prerequisites met.";
    case 7: {
        IDs a, b;
        for (int i = 0; i < graph.size(); i++)
            (game.player.color[i] ? b : a).push_back(i);
        return "Radio A    " + list(a) + "   |   Radio B    " + list(b);
    }
    case 8:
        return "Critical districts    " + list(game.player.points) + "   |   Bridges    " + list(game.player.bridges);
    default:
        return "Loads " + list(game.loads, " + ") + "   |   Delivered " + to_string(game.player.total) +
               "   |   Cut capacity " + to_string(game.player.cutCapacity);
    }
}
static string comparison()
{
    if (mission == 5 || mission == 4)
        return "Streets " + list(game.demo.selected) + "      Minimum cost " + to_string(game.demo.total);
    return referenceAnswer(mission + 1);
}
void DrawResult()
{
    DrawHeader();
    Grid(40, 120, 1198, 602);
    DrawRectangle(66, 164, 794, 489, Panel);
    DrawRectangle(80, 180, 766, 460, Background);
    DrawRectangle(66, 164, 794, 5, passed ? Gold : Red);
    DrawUIText(passed ? "ACCESS GRANTED" : "ACCESS DENIED", 97, 198, 21, passed ? Teal : Red);
    DrawUIText(MissionNames[mission], 95, 232, 37, TextMain);
    for (int i = 0; i < 3; i++)
    {
        int x = 124 + i * 63;
        for (int j = 0; j < 5; j++)
        {
            Vector2 a = {float(x), 323};
            float t = (j * 72 - 90) * DEG2RAD;
            DrawTriangle(a, {x + 10 * cosf(t + .63f), 323 + 10 * sinf(t + .63f)},
                         {x + 24 * cosf(t), 323 + 24 * sinf(t)}, i < stars ? Gold : Blue);
            DrawTriangle(a, {x + 24 * cosf(t), 323 + 24 * sinf(t)},
                         {x + 10 * cosf(t - .63f), 323 + 10 * sinf(t - .63f)}, i < stars ? Gold : Blue);
        }
    }
    DrawUIText(TextFormat("%d / 3 stars     Errors %d     Hints %d", stars, game.mistakes, game.hints), 306, 309, 21,
               TextMain);
    const char *reason = game.failed() ? "The route reached the heat limit. Try a cheaper street."
                         : !passed     ? "Check failed. Try another plan."
                         : stars == 3  ? "Optimal solution with no mistakes."
                         : stars == 2  ? "Within 125% of the cheapest route, with at most one error."
                         : game.budget ? "Valid escape, outside the two-star requirements."
                                       : "Mission cleared. Try a clean run for three stars.";
    FitParagraph(reason, 98, 365, 723, 49, 22, TextMain);
    if (game.budget)
    {
        long long best = game.demo.distance.back();
        DrawUIText("ROUTE", 98, 426, 16, Blue);
        DrawUIText("DISTRICTS", 278, 426, 16, Blue);
        DrawUIText("COST", 590, 426, 16, Blue);
        DrawUIText("HEAT", 705, 426, 16, Blue);
        DrawUIText("Your run", 98, 459, 21, Gold);
        DrawUIText(list(game.route, "  >  ").c_str(), 278, 459, 21, TextMain);
        DrawUIText(TextFormat("%lld", game.cost), 590, 459, 21, Gold);
        DrawUIText(TextFormat("%d / %d", game.heat, game.budget), 705, 459, 21, TextMain);
        DrawLine(98, 497, 822, 497, PanelLight);
        auto optimal = game.demo.route(graph.size() - 1);
        DrawUIText("Cheapest", 98, 510, 21, Teal);
        DrawUIText(list(optimal, "  >  ").c_str(), 278, 510, 21, TextMain);
        DrawUIText(TextFormat("%lld", best), 590, 510, 21, Teal);
        DrawUIText(TextFormat("%lld / %d", mission == 2 ? best : 2LL * ((long long)optimal.size() - 1), game.budget),
                   705, 510, 21, TextMain);
        DrawUIText(game.cost == best ? "You matched the cheapest route."
                                     : TextFormat("The cheapest route saves %lld in travel cost.", game.cost - best),
                   98, 559, 19, TextMuted);
    }
    else
    {
        DrawUIText("YOUR RUN", 98, 418, 16, Gold);
        FitParagraph(actual().c_str(), 98, 442, 728, 50, 22, TextMain);
        DrawLine(98, 496, 823, 496, PanelLight);
        DrawUIText(game.budget    ? "CHEAPEST ROUTE"
                   : mission == 9 ? "MAXIMUM FLOW"
                                  : "ONE VALID EXAMPLE",
                   98, 511, 16, Blue);
        FitParagraph(comparison().c_str(), 98, 539, 725, 57, 21, TextMain);
    }
    if (saveError)
        DrawUIText("Could not save. Progress is available only in this session.", 98, 599, 18, Red);
    DrawPanel(910, 225, 300, 385, "NEXT MOVE");
    if (passed && mission < 9 && Clicked(Button(942, 293, 230, 50, "Next mission", Gold)))
    {
        PrepareMission(mission + 1);
        return;
    }
    if (Clicked(Button(942, 365, 230, 50, "Replay", PanelLight)))
    {
        PrepareMission(mission);
        return;
    }
    if (Clicked(Button(942, 437, 230, 50, "Campaign map", PanelLight)))
        page = 1;
    if (Clicked(Button(942, 509, 230, 50, "Main menu", PanelLight)))
        page = 0;
}
} // namespace GUI
