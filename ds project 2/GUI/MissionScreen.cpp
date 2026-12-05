#include "AppState.h"
#include <cstdio>
#include <iostream>

using namespace std;

namespace GUI
{
void DrawMission()
{
    DrawHeader();

    char heading[100];
    snprintf(heading, sizeof(heading), "MISSION %02d  /  %s", mission + 1, MissionNames[mission]);
    DrawUIText(heading, 48, 112, 22, TextMain);
    DrawUIText(AlgorithmNames[mission], 49, 143, 16, Gold);
    DrawWrapped(MissionBriefs[mission], 320, 141, 530, 16, TextMuted);

    DrawPanel(40, 174, 830, 485, "CITY NETWORK");
    DrawUIText("Click a vertex or street to inspect it.", 60, 213, 15, TextMuted);
    const AlgorithmState *state = nullptr;

    if (!result.states.empty())
    {
        state = &result.states[stateIndex];
    }
    DrawGraph(state);
    DrawStatePanel(state);

    if (Clicked(Button(48, 690, 138, 48, "Run", Gold)))
    {
        RunAlgorithm();
    }

    if (Clicked(Button(202, 690, 138, 48, "Step", Blue)))
    {
        if (result.states.empty())
        {
            RunAlgorithm();
        }
        else if (stateIndex + 1 < (int)result.states.size())
        {
            ++stateIndex;
        }
    }

    if (Clicked(Button(356, 690, 138, 48, "Restart", PanelLight)))
    {
        RunAlgorithm();
        stateIndex = 0;
        validated = false;
        passed = false;
        mistakes = 0;
        heat = 0;
    }

    if (Clicked(Button(510, 690, 138, 48, "Check", Green)))
    {
        passed = ValidateMission();
        validated = true;

        if (passed)
        {
            completed[mission] = true;
            cout << "Good run. Mission " << mission + 1 << " is clear." << endl;
        }
        else
        {
            cout << "Not quite yet. Check the mission note and try again." << endl;
        }

        page = 4;
    }

    if (Clicked(Button(1070, 690, 168, 48, "Campaign", Panel)))
    {
        page = 1;
    }

    if (mission == 1)
    {
        DrawTraversalModeButtons();
    }

    SelectGraphItem();
}

void DrawTraversalModeButtons()
{
    const char *labels[3] = {"BFS", "DFS", "Components + cycle"};
    const int positions[3] = {555, 645, 735};
    const int widths[3] = {82, 82, 128};

    for (int index = 0; index < 3; ++index)
    {
        Color color = PanelLight;

        if (traversalMode == index)
        {
            color = Gold;
        }

        const Rectangle modeButton = Button((float)positions[index], 208, (float)widths[index], 34, labels[index], color);

        if (Clicked(modeButton))
        {
            traversalMode = index;
            result = Result{};
            stateIndex = 0;
            validated = false;
        }
    }
}
}

