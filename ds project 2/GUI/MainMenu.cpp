#include "AppState.h"
namespace GUI
{
void DrawMainMenu()
{
    DrawHeader();
    Grid(40, 130, 1200, 610);
    Vault(334, 425, 251);
    DrawRectangle(650, 156, 568, 534, Panel);
    DrawRectangle(650, 156, 568, 4, Gold);
    DrawUIText("OPERATIONS   /   01", 705, 202, 18, Gold);
    DrawUIText("Break the lockdown", 704, 242, 44, TextMain);
    DrawWrapped("The vault is open. Get your crew through ten security zones to the airfield.", 706, 310, 454, 23,
                TextMuted);
    if (Clicked(Button(706, 415, 450, 60, campaign.best[0] ? "Continue campaign" : "Start campaign", Gold)))
        page = 1;
    if (Clicked(Button(706, 494, 450, 60, "How to play", PanelLight)))
        page = 2;
    if (Clicked(Button(706, 573, 450, 60, "Exit", PanelLight)))
        closeRequested = true;
    DrawUIText("SUBLEVEL  05    /    VAULT ACCESS", 189, 713, 17, Blue);
}
} // namespace GUI
