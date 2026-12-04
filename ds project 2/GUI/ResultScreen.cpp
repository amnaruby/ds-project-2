#include "AppState.h"
#include "../backend/ReferenceGraphs.h"

namespace GUI
{
void DrawResult()
{
    DrawHeader();
    const char *resultHeading = "MISSION NEEDS ANOTHER RUN";
    Color resultColor = Red;

    if (passed)
    {
        resultHeading = "MISSION CLEARED";
        resultColor = Green;
    }

    DrawUIText(resultHeading, 70, 148, 30, resultColor);
    DrawUIText(MissionNames[mission], 72, 198, 21, TextMain);

    DrawPanel(70, 252, 800, 340, "VALIDATION");
    const char *validationMessage = "The result did not pass validation.";

    if (validated && passed)
    {
        validationMessage = "The result passed the backend correctness check.";

        if (mistakes > 0)
        {
            validationMessage = "Correct result, but a wrong choice lowered your star score.";
        }
    }
    else if (mission == 0 && selectedVertex != 1)
    {
        validationMessage = "Select vertex 1 to inspect its degree and neighbours.";
    }
    else if (mission != 0 && result.states.empty())
    {
        validationMessage = "Run the algorithm, then step through its states before checking.";
    }
    else if (mission != 0 && stateIndex < (int)result.states.size() - 1)
    {
        validationMessage = "Use Step until the final state, then check your result.";
    }

    DrawUIText(validationMessage, 98, 300, 18, resultColor);

    const char *starDisplay = "---";
    if (passed)
    {
        starDisplay = "***";

        if (mistakes == 1)
        {
            starDisplay = "**-";
        }
        else if (mistakes > 1)
        {
            starDisplay = "*--";
        }
    }
    DrawUIText(starDisplay, 98, 352, 42, Gold);
    DrawUIText("Reference outcome", 98, 426, 17, Gold);
    DrawWrapped(referenceAnswer(mission + 1).c_str(), 98, 458, 730, 19, TextMain);
    DrawWrapped("Return to the mission to inspect the full trace, or continue through the campaign.", 98, 530, 730, 16, TextMuted);

    DrawPanel(910, 252, 300, 340, "NEXT MOVE");

    const char *firstButtonLabel = "Replay mission";

    if (passed && mission < 9)
    {
        firstButtonLabel = "Next mission";
    }

    if (Clicked(Button(944, 316, 228, 54, firstButtonLabel, Blue)))
    {
        if (passed && mission < 9)
        {
            PrepareMission(mission + 1);
        }
        else
        {
            PrepareMission(mission);
        }
    }

    if (Clicked(Button(944, 392, 228, 54, "Campaign map", Gold)))
    {
        page = 1;
    }

    if (Clicked(Button(944, 468, 228, 54, "Main menu", PanelLight)))
    {
        page = 0;
    }
}
}

