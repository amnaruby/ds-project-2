#include "AppState.h"

namespace GUI
{
void DrawInstructions()
{
    DrawHeader();
    DrawUIText("HOW TO PLAY", 54, 132, 28, TextMain);

    DrawPanel(54, 184, 700, 440, "MISSION CONTROLS");
    DrawWrapped("Run computes the mission algorithm. Step reveals one recorded event. Restart resets the mission. Check validates the completed algorithm and opens the result screen.", 82, 230, 640, 20, TextMain);
    DrawWrapped("Click vertices and streets on the graph to inspect IDs, degree, neighbours, weights and capacities. Gold marks the current event; green marks accepted output.", 82, 330, 640, 20, TextMain);
    DrawWrapped("For route missions, travel cost and gameplay heat are separate. Bellman-Ford edge weights stay unchanged.", 82, 430, 640, 20, TextMain);
    DrawWrapped("The state panel shows the algorithm trace, including its frontier, order, distances, selected edges or flow.", 82, 520, 640, 20, TextMain);

    DrawPanel(790, 184, 430, 440, "VISUAL KEY");
    DrawCircle(835, 252, 12, Color{99, 115, 130, 255});
    DrawUIText("Unvisited", 860, 243, 18, TextMain);
    DrawCircle(835, 310, 12, Gold);
    DrawUIText("Current step", 860, 301, 18, TextMain);
    DrawCircle(835, 368, 12, Blue);
    DrawUIText("Selected by you", 860, 359, 18, TextMain);
    DrawCircle(835, 426, 12, Green);
    DrawUIText("Accepted result", 860, 417, 18, TextMain);
    DrawCircle(835, 484, 12, Red);
    DrawUIText("Invalid choice", 860, 475, 18, TextMain);

    if (Clicked(Button(54, 650, 180, 48, "Back", Panel)))
    {
        page = 0;
    }

    if (Clicked(Button(260, 650, 230, 48, "Open campaign", Gold)))
    {
        page = 1;
    }
}
}

