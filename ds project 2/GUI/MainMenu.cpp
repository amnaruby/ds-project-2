#include "AppState.h"

namespace GUI
{
void DrawMainMenu()
{
    DrawHeader();
    DrawUIText("The alarm is live.", 74, 182, 44, TextMain);
    DrawWrapped("Read the streets, trace the algorithms, and get the crew to the airfield.", 78, 250, 700, 22, TextMuted);

    DrawRectangleRounded({78, 350, 720, 270}, 0.04f, 8, Panel);
    DrawUIText("TEN MISSIONS  /  FIVE ACTS", 110, 386, 20, Gold);
    DrawUIText("Explore graph data structures and algorithm traces.", 110, 438, 21, TextMain);
    DrawUIText("Every run reveals recorded intermediate states.", 110, 474, 21, TextMain);
    DrawUIText("Click vertices and streets to inspect the map.", 110, 510, 21, TextMain);

    DrawRectangleRounded({860, 160, 340, 470}, 0.04f, 8, PanelLight);
    DrawUIText("READY TO MOVE?", 900, 212, 18, Gold);

    if (Clicked(Button(900, 280, 250, 58, "Start campaign", Gold)))
    {
        page = 1;
    }

    if (Clicked(Button(900, 360, 250, 58, "How to play", Blue)))
    {
        page = 2;
    }

    if (Clicked(Button(900, 440, 250, 58, "Exit", Panel)))
    {
        closeRequested = true;
    }
}
}

