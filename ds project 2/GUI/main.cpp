#include "AppState.h"
#include <iostream>

using namespace std;

int main()
{
    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(GUI::ScreenWidth, GUI::ScreenHeight, "Vault Heist: The Escape Network");
    cout << "Game window opened." << endl;
    SetExitKey(KEY_NULL);
    GUI::campaign.load(Campaign::location());
    GUI::InitializeUI();
    SetTargetFPS(60);
    cout << "Game is running." << endl;

    while (!WindowShouldClose() && !GUI::closeRequested)
    {
        GUI::HandleBackNavigation();
        GUI::UpdateAudio();
        BeginDrawing();
        ClearBackground(GUI::Background);

        switch (GUI::page)
        {
        case 0:
            GUI::DrawMainMenu();
            break;
        case 1:
            GUI::DrawCampaign();
            break;
        case 2:
            GUI::DrawInstructions();
            break;
        case 3:
            GUI::DrawMission();
            break;
        case 4:
            GUI::DrawResult();
            break;
        case 5:
            GUI::DrawSettings();
            break;
        }

        EndDrawing();
    }

    GUI::ShutdownUI();
    CloseWindow();
    return 0;
}