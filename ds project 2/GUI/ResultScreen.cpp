#include "../backend/ReferenceGraphs.h"
#include "AppState.h"
#include <cmath>
namespace GUI
{
void DrawResult()
{
    DrawHeader();
    Grid(40, 120, 1198, 602);
    DrawRectangle(66, 164, 794, 489, Panel);
    DrawRectangle(66, 164, 794, 5, passed ? Gold : Red);
    DrawUIText(passed ? "ACCESS GRANTED" : "ACCESS DENIED", 97, 198, 18, passed ? Gold : Red);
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
    DrawWrapped(reason, 98, 371, 723, 21, TextMain);
    if (game.budget)
        DrawUIText(TextFormat("Cost %lld   /   Best %lld     Heat %d of %d", game.cost, game.demo.distance.back(),
                              game.heat, game.budget),
                   98, 427, 19, Gold);
    if (!mission)
        DrawUIText("4 / 4 correct    Lists show neighbours. Matrix cells mark direct links.", 98, 427, 18, Gold);
    DrawUIText(passed ? "ONE VERIFIED SOLUTION" : "FIELD REPORT", 98, 484, 16, Blue);
    DrawWrapped(passed ? referenceAnswer(mission + 1).c_str() : game.feedback.c_str(), 98, 518, 716, 19, TextMain);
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
