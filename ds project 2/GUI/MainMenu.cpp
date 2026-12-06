#include "AppState.h"

namespace GUI
{
    void DrawMainMenu()
    {
        static int selectedMenuItem = 0;

        bool hasCustomBg = DrawMenuBackground();

        if(hasCustomBg){DrawRectangleRounded({685,130,540,560},.08f,8,Panel);DrawRectangleRoundedLinesEx({685,130,540,560},.08f,8,2,Lavender);DrawRectangle(0,0,1280,101,Background);}
        if (!hasCustomBg)
        {
            Grid(0, 0, ScreenWidth, ScreenHeight);
            Vault(315, 425, 235);
            DrawRectangleRounded({ 685.0f, 130.0f, 540.0f, 560.0f }, 0.08f, 8, Panel);
            DrawRectangleRoundedLinesEx({ 685.0f, 130.0f, 540.0f, 560.0f }, 0.08f, 8, 3.0f, Gold);
        }

        DrawRectangle(42, 32, 6, 43, Gold);
        DrawUIText("VAULT HEIST", 65, 25, 29, TextMain);
        DrawUIText("THE ESCAPE NETWORK", 66, 60, 15, Gold);
        DrawUIText("SECURE CHANNEL     /     VH-02", 932, 43, 16, Blue);

        DrawRectangle(168,720,340,34,Background);
        DrawUIText("SUBLEVEL 05   /   VAULT ACCESS", 188, 728, 14, TextMuted);

        int cleared = 0;
        for (int s : campaign.best)
        {
            cleared += s > 0;
        }

        int frameCenterX = 955;

        const char* opHeader = TextFormat("OPERATIONS  /  %02d", cleared < 10 ? cleared + 1 : 10);
        DrawUIText(opHeader, frameCenterX - (int)(MeasureUIText(opHeader, 15) / 2.0f), 205, 15, Gold);

        const char* titleText = "Break the lockdown";
        DrawUIText(titleText, frameCenterX - (int)(MeasureUIText(titleText, 30) / 2.0f), 240, 30, TextMain);

        const char* desc1 = "The vault is open. Get your crew through";
        const char* desc2 = "ten security zones to the airfield.";
        DrawUIText(desc1, frameCenterX - (int)(MeasureUIText(desc1, 17) / 2.0f), 296, 17, TextMuted);
        DrawUIText(desc2, frameCenterX - (int)(MeasureUIText(desc2, 17) / 2.0f), 322, 17, TextMuted);

        const char* items[] = { "Play", "How to play", "Settings", "Exit" };
        Vector2 mouse = GetMousePosition();

        for (int i = 0; i < 4; i++)
        {
            float y = 376.0f + i * 68.0f;
            Rectangle hitBox = { (float)(frameCenterX - 150), y, 300.0f, 52.0f };
            if (CheckCollisionPointRec(mouse, hitBox))
            {
                selectedMenuItem = i;
            }
        }

        for (int i = 0; i < 4; i++)
        {
            float y = 376.0f + i * 68.0f;
            Rectangle hitBox = { (float)(frameCenterX - 150), y, 300.0f, 52.0f };
            bool isSelected = (selectedMenuItem == i);

            int fontSize = 29;
            float textW = MeasureUIText(items[i], (float)fontSize);
            int textX = frameCenterX - (int)(textW / 2.0f);
            int textY = (int)y + 12;

            if(isSelected)DrawRectangleRounded(hitBox,.25f,6,Gold);
            Color itemColor = isSelected ? Background : TextMain;
            DrawUIText(items[i], textX, textY, fontSize, itemColor);

            if (isSelected)
            {
                DrawMenuArrow(frameCenterX - 172, textY + fontSize / 2);
                DrawMenuArrow2(frameCenterX + 172, textY + fontSize / 2);
            }

            if (Clicked(hitBox))
            {
                if (i == 0)
                {
                    page = 1;
                    return;
                }
                else if (i == 1)
                {
                    page = 2;
                    return;
                }
                else if (i == 2)
                {
                    page = 5;
                    return;
                }
                else if (i == 3)
                {
                    closeRequested = true;
                    return;
                }
            }
        }
    }
}
