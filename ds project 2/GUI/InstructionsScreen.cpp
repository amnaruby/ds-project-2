#include "AppState.h"
namespace GUI
{
void DrawInstructions()
{
    DrawHeader();
    DrawUIText("Field manual", 48, 133, 36, TextMain);
    const char *names[] = {"Read the map", "Choose your move",     "Ask for backup",
                           "Manage heat",  "Watch a practice run", "Clear the zone"};
    const char *text[] = {
        "Circles are districts. Lines are streets. An arrow means you can only travel one way.",
        "Follow the prompt below the map. Click a circle, street label or answer. A double ring marks an open choice.",
        "Hints are free. Ask for the rule, narrow the search, then highlight a move. You still make the choice.",
        "Only travel raises heat. Reach the limit and the route fails. Toll Trap charges two per street, even on "
        "rebates.",
        "Practice shows the algorithm. Step walks through events. Resume returns to your attempt. Details opens the "
        "full tables.",
        "Press Check when ready. A clean optimal run earns three stars. Only routes can earn two. Errors never cost "
        "saved stars."};
    for (int i = 0; i < 6; i++)
    {
        int x = 48 + 604 * (i % 2), y = 200 + 144 * (i / 2);
        DrawRectangle(x, y, 578, 130, Panel);
        DrawUIText(TextFormat("0%d    %s", i + 1, names[i]), x + 20, y + 13, 22, Gold);
        DrawWrapped(text[i], x + 20, y + 47, 535, 18, TextMain);
    }
    if (Clicked(Button(48, 650, 180, 50, "Back", PanelLight)))
        page = 0;
    if (Clicked(Button(941, 650, 289, 50, "Open campaign", Gold)))
        page = 1;
}
} // namespace GUI
