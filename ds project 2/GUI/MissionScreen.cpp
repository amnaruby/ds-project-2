#include "AppState.h"
#include "Map.h"
using namespace std;
namespace GUI
{
const char *objective[] = {"Repair the missing records. Answer four questions about the streets.",
                           "Find the isolated crew and trace a loop before patrols arrive.",
                           "Beat the lockdown. Find the cheapest route from 0 to 4.",
                           "A toll rebate changes the route. Reach 4 at the lowest cost.",
                           "Connect every district with the cheapest tunnel network.",
                           "Power every district from a starting point of your choice.",
                           "Open the security gates in an order that respects every lock.",
                           "Split the crew so neighbours always belong to opposite teams.",
                           "Find the districts and roads that could split the network.",
                           "Move as many supplies as possible from the vault to the airfield."};
struct Brief
{
    const char *story;
    const char *move;
    const char *lesson;
};
const Brief briefs[] = {
    {"The alarm wiped the city records. Your crew needs a reliable map before leaving the vault.",
     "Read the record on the right. Click one answer below the map for each of four questions.",
     "Circles are districts. Lines are streets. Count the streets touching a district to find its degree."},
    {"The radio has gone quiet. Two scouts are missing on the other side of the city.",
     "Start at 0. Scan nearby districts first, then follow one path deeply. Find the isolated pair and trace a loop.",
     "BFS keeps a waiting line. DFS follows a branch to its end and returns to the last fork."},
    {"Patrols are closing in. Your driver needs a low-cost route from the Vault to the Airfield.",
     "Tap the lowest unsettled cost until every district is priced. Then trace your own route from 0 to 4.",
     "Dijkstra checks cheaper connections after each pick. Only travel raises heat. Stay below 13."},
    {"A toll refund changes the escape plan. An expensive road may now lead to a cheaper trip.",
     "Check the rebate, compare two price sweeps, then trace a route from 0 to 4. Stay below 11 heat.",
     "Bellman-Ford checks streets again because a negative toll can lower an earlier price. Each move adds two heat."},
    {"The surface roads are watched. Your crew must join the districts through tunnels.",
     "For each amber street, choose Connect or Skip. Finish with every district connected.",
     "Kruskal considers cheap streets first. Two ends already in one group would create a loop."},
    {"The blackout has reached the escape lifts. Bring every district back online.",
     "Pick a generator district. Click a cheapest street label linking power to a dark district.",
     "Prim grows one connected network. A street between two dark districts cannot carry power yet."},
    {"The lift and gate have separate locks. The whole crew must be ready before extraction.",
     "Tap an open task. Get the keycard and restore power, then unlock the gate and call the lift in any legal order.",
     "An arrow points to the task that must wait. A task opens when all incoming requirements are complete."},
    {"Two radio channels are available. Nearby scouts interfere if they share a channel.",
     "Choose A or B for each amber district. Start with either team and keep neighbours apart.",
     "Two-colouring works when every street joins different teams. A dashed warning marks a conflict."},
    {"A single outage could strand the crew. Find the weak spots before the patrol cuts power.",
     "Tap critical districts first, then street labels. Each test starts with the original map.",
     "If a removal splits the map, the district is an articulation point or the street is a bridge."},
    {"The last truck is waiting at the airfield. Send the crew supplies through streets with limited space.",
     "Click 0, then each stop to 5 using the fewest open streets. Choose the load and press Send. Repeat until "
     "blocked.",
     "Each label shows used space / capacity. The least spare space on a route limits the shipment."}};
void DrawBriefing()
{
    DrawHeader();
    Grid(40, 125, 1195, 608);
    DrawRectangle(86, 151, 1108, 532, Panel);
    DrawRectangle(86, 151, 1108, 4, Gold);
    DrawUIText(TextFormat("MISSION  %d.%d     /     FIELD BRIEFING", mission / 2 + 1, mission % 2 + 1), 125, 187, 18,
               Gold);
    DrawUIText(MissionNames[mission], 123, 222, 40, TextMain);
    auto &b = briefs[mission];
    DrawWrapped(b.story, 126, 287, 990, 24, TextMain);
    DrawLine(126, 372, 1150, 372, PanelLight);
    DrawUIText("YOUR MOVE", 126, 401, 18, Gold);
    FitParagraph(b.move, 126, 438, 465, 144, 23, TextMain);
    DrawUIText(AlgorithmNames[mission], 655, 401, 20, TextMuted);
    FitParagraph(b.lesson, 655, 438, 486, 144, 23, TextMain);
    if (Clicked(Button(126, 594, 189, 53, "Campaign", PanelLight)))
        page = 1;
    if (Clicked(Button(880, 594, 260, 53, "Start mission", Gold)))
        briefing = false;
    DrawUIText("Hints are free. Replays skip this briefing.", 351, 609, 18, TextMuted);
}
void answer(int x)
{
    beforeAction = game.view;
    chosen = x;
    auto input = game.next().input;
    int phase = game.phase, edge = game.candidate;
    if (game.submit(x))
    {
        Map::accepted(input, x, phase, edge);
        actionTime = GetTime();
    }
    else
        actionTime = -10;
    if (game.failed())
        Finish();
}
void DrawMission()
{
    if (briefing)
    {
        DrawBriefing();
        return;
    }
    DrawUIText(TextFormat("ACT %02d   /   %d.%d", mission / 2 + 1, mission / 2 + 1, mission % 2 + 1), 42, 25, 17, Gold);
    FitText(MissionNames[mission], 42, 48, 413, 37, TextMain);
    FitParagraph(objective[mission], 470, 24, 508, 82, 23, TextMuted);
    DrawUIText(TextFormat("Errors %d    Hints %d", game.mistakes, game.hints), 1000, 30, 20, TextMain);
    if (game.budget)
        DrawUIText(TextFormat("Heat  %d / %d", game.heat, game.budget), 1000, 63, 21, Gold);
    DrawRectangle(40, 115, 823, 482, Panel);

    DrawUIText(showingDemo ? "PRACTICE   /   NO SCORE" : "FACILITY   /   LIVE MAP", 58, 124, 19, TextMain);
    auto s = showingDemo ? &game.demo.states.at(frame) : &game.view;
    AlgorithmState display;
    if (mission == 3 && !showingDemo && !game.reviewing() && !game.done() && game.next().item >= 0 &&
        game.next().input == Input::Choice)
    {
        display = *s;
        display.edge = game.next().item;
        s = &display;
    }
    auto area = Map::bounds;
    BeginScissorMode(int(area.x), int(area.y), int(area.width), int(area.height));
    Map::terrain();
    DrawGraph(s);
    EndScissorMode();
    DrawStatePanel(s);
    float fraction = game.done()    ? 1.f
                     : mission == 4 ? float(game.player.selected.size()) / (graph.size() - 1)
                     : mission == 9 ? float(game.player.total) / game.demo.total
                                    : float(game.cursor) / game.decisions.size();
    if (!showingDemo && !game.done() && mission != 9 && mission != 5 && mission != 4)
        DrawUIText(TextFormat("%d / %d", int(game.cursor + 1), int(game.decisions.size())), 770, 124, 19, TextMuted);
    DrawRectangle(40, 598, 823, 4, PanelLight);
    DrawRectangle(40, 598, int(823 * fraction), 4, Gold);
    DrawRectangleRounded({40, 606, 1201, 39}, .22f, 6, Gold);
    if (showingDemo)
    {
        DrawUIText(TextFormat("Event %d of %d    /    %s", frame + 1, (int)game.demo.states.size(), s->event.c_str()),
                   56, 612, 23, Background);
        if (Clicked(Button(48, 658, 160, 42, "Resume", Blue)))
        {
            showingDemo = false;
            return;
        }
        if (mission == 1)
            DrawTraversalModeButtons();
    }
    else if (game.reviewing())
    {
        DrawUIText("Follow each arrow. A lower cost can reach more districts on the next pass.", 56, 612, 23,
                   Background);
        bool step = Clicked(Button(48, 650, 186, 49, "Next step", Gold));
        bool skip = Clicked(Button(252, 650, 215, 49, "Skip to question", PanelLight));
        if (step || skip)
        {
            beforeAction = game.view;
            actionTime = skip ? -10 : GetTime();
            game.advanceReview(skip);
            game.feedback.clear();
        }
    }
    else
    {
        string prompt = game.done() ? "All actions complete. Check your work." : game.next().prompt;
        if (mission == 6 && !game.done())
            prompt = "Tap an open task. Its incoming arrows must all be cleared.";
        FitText(prompt.c_str(), 56, 611, 1164, 25, Background);
        if (!game.done())
        {
            auto &d = game.next();
            if (d.input == Input::Choice || d.input == Input::Dispatch || d.input == Input::Group)
            {
                float w = 804.f / d.labels.size();
                for (int i = 0; i < (int)d.labels.size(); i++)
                    if (Clicked(Button(48 + i * w, 650, w - 9, 49, d.labels[i].c_str(),
                                       game.help == 3 && game.suggestion() == i ? Gold : PanelLight)))
                    {
                        answer(i);
                        return;
                    }
            }
            else
            {
                DrawUIText(d.input == Input::Edge ? "Click a street label on the map."
                                                  : "Click a numbered circle on the map.",
                           54, 659, 23, TextMain);
                SelectGraphItem();
                int x = d.input == Input::Edge ? selectedEdge : selectedVertex;
                if (x >= 0)
                {
                    answer(x);
                    return;
                }
            }
            if (Clicked(Button(890, 650, 350, 48,
                               game.help == 0   ? "Hint  1 / 3"
                               : game.help == 1 ? "Hint  2 / 3"
                               : game.help == 2 ? "Show next step"
                                                : "Show again",
                               Gold, true)))
            {
                if (game.help == 3)
                {
                    game.help = 2;
                }
                game.hint();
                return;
            }
        }
        string message = game.guidance.empty() ? game.feedback : game.guidance;
        if (message.empty() && mission == 0)
            message = "Each circle is a district. Count the streets touching it to find its degree.";
        if (message.empty() && mission == 1)
            message = "Start at the double ring around the Vault.";
        if (!message.empty())
        {
            DrawRectangle(48, 516, 806, 76, Background);
            DrawRectangle(48, 516, 6, 76, game.wrong ? Red : Gold);
            FitParagraph(message.c_str(), 68, 521, 775, 68, 22, game.wrong ? Red : TextMain);
        }
    }
    if (mission && Clicked(Button(48, 729, 154, 46, "Practice", PanelLight, mission != 0)) && mission)
    {
        RunAlgorithm();
        return;
    }
    if (mission &&
        Clicked(Button(216, 729, 140, 46,
                       showingDemo ? "Step"
                       : details   ? "Summary"
                                   : "Details",
                       PanelLight, mission != 0)) &&
        mission)
    {
        if (!showingDemo)
            details = !details;
        else if (frame + 1 < (int)game.demo.states.size())
            frame++;
        return;
    }
    if (Clicked(Button(370, 729, 144, 46, "Restart", PanelLight)))
    {
        PrepareMission(mission);
        return;
    }
    if (game.done() && !showingDemo && Clicked(Button(528, 729, 145, 46, "Check", Gold, !showingDemo && game.done())) &&
        !showingDemo && game.done())
    {
        Finish();
        return;
    }
    if (!showingDemo && Clicked(Button(855, 729, 197, 46, "Briefing", PanelLight)))
    {
        briefing = true;
        return;
    }
    if (!showingDemo && mission == 9 && !game.walk.empty() && Clicked(Button(686, 729, 156, 46, "Undo stop", Blue)))
    {
        game.undoHop();
        Map::reset(game.walk.empty() ? 0 : game.walk.back());
        actionTime = -10;
        return;
    }
    if (Clicked(Button(1070, 729, 168, 46, "Campaign", Panel)))
        page = 1;
}
void DrawTraversalModeButtons()
{
    const char *names[] = {"BFS", "DFS", "Components"};
    for (int i = 0; i < 3; i++)
        if (Clicked(Button(250 + 180.f * i, 658, 165, 42, names[i], PanelLight)))
        {
            for (int j = 0; j < (int)game.demo.states.size(); j++)
            {
                const auto &label = game.demo.states[j].event;
                if (i == 0 || (i == 1 && label.find("DFS ") == 0) ||
                    (i == 2 && label.find("BFS ") != 0 && label.find("DFS ") != 0))
                {
                    frame = j;
                    break;
                }
            }
            selectedVertex = selectedEdge = -1;
            return;
        }
}
} // namespace GUI
