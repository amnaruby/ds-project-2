#include "AppState.h"

namespace GUI
{
    void DrawSettings()
    {
        bool hasCustomBg = DrawInstructionsBackground();

        if (hasCustomBg)
        {
            DrawRectangle(0, 0, ScreenWidth, ScreenHeight, { 12, 14, 22, 110 });
            DrawRectangle(0, 0, ScreenWidth, 104, { 15, 18, 26, 200 });
        }

        DrawHeader();

        if (hasCustomBg)
        {
            DrawRectangleRounded({ 36.0f, 124.0f, 220.0f, 54.0f }, 0.12f, 6, { 18, 22, 32, 215 });
        }

        DrawUIText("Settings", 48, 133, 36, TextMain);

        Rectangle card = { 340.0f, 250.0f, 600.0f, 220.0f };
        Color cardFill = hasCustomBg ? Color{ 20, 24, 34, 230 } : Panel;

        DrawRectangleRounded(card, 0.08f, 6, cardFill);
        if (hasCustomBg)
        {
            DrawRectangleRoundedLinesEx(card, 0.08f, 6, 1.5f, { 60, 70, 88, 220 });
        }
        DrawRectangle((int)card.x, (int)card.y, (int)card.width, 3, Gold);

        DrawUIText("AUDIO", (int)card.x + 28, (int)card.y + 24, 16, Blue);
        DrawUIText("Background music", (int)card.x + 28, (int)card.y + 52, 26, TextMain);

        const char* toggleLabel = musicEnabled ? "Music: ON" : "Music: OFF";
        Color toggleColor = musicEnabled ? Teal : PanelLight;

        if (Clicked(Button(card.x + 28, card.y + 148, 220, 48, toggleLabel, toggleColor)))
        {
            ToggleMusic();
        }

        if (Clicked(Button(48, 650, 180, 50, "Back", PanelLight)))
        {
            page = 0;
        }
    }
}