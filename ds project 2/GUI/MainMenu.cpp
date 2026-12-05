#include "AppState.h"
namespace GUI
{
    namespace
    {
        int selectedMenuOption = 0;

        bool MenuSlotButton(int index, float x, float y, float width, float height, const char* label, Color textColor)
        {
            Rectangle rect = { x, y, width, height };
            Vector2 mouse = GetMousePosition();
            bool hover = IsCursorOnScreen() && CheckCollisionPointRec(mouse, rect);

            if (hover)
            {
                selectedMenuOption = index;
            }

            bool active = (selectedMenuOption == index);

            int fontSize = 32;
            float textW = MeasureUIText(label, (float)fontSize);
            float textH = MeasureUIHeight(label, (float)fontSize);
            int labelX = (int)(x + (width - textW) / 2.0f);
            int labelY = (int)(y + (height - textH) / 2.0f);
            int arrowCenterY = (int)(y + height / 2.0f);

            if (active)
            {
                DrawMenuArrow(labelX - 28, arrowCenterY);
                DrawMenuArrow2(labelX + (int)textW + 28, arrowCenterY);
            }

            DrawUIText(label, labelX, labelY, fontSize, active ? Gold : textColor);

            return Clicked(rect);
        }

        void DrawCenteredMenuText(const char* text, int centerX, int y, int fontSize, Color color)
        {
            int x = centerX - (int)(MeasureUIText(text, (float)fontSize) / 2.0f);
            DrawUIText(text, x, y, fontSize, color);
        }
    }

    void DrawMainMenu()
    {
        bool hasCustomBg = DrawMenuBackground();
        DrawHeader();

        if (!hasCustomBg)
        {
            Grid(40, 130, 1200, 610);
            Vault(334, 425, 251);
            DrawRectangle(650, 156, 568, 534, Panel);
            DrawRectangle(650, 156, 568, 4, Gold);
        }

        if (hasCustomBg)
        {
            int panelCenterX = 955;

            DrawCenteredMenuText("OPERATIONS   /   01", panelCenterX, 200, 17, Gold);
            DrawCenteredMenuText("Break the lockdown", panelCenterX, 234, 38, TextMain);
            DrawCenteredMenuText("The vault is open. Get your crew through", panelCenterX, 294, 20, TextMuted);
            DrawCenteredMenuText("ten security zones to the airfield.", panelCenterX, 322, 20, TextMuted);

            float buttonW = 400.0f;
            float buttonX = (float)panelCenterX - buttonW / 2.0f;

            if (MenuSlotButton(0, buttonX, 388.0f, buttonW, 62.0f, "Play", TextMain))
                page = 1;
            if (MenuSlotButton(1, buttonX, 466.0f, buttonW, 62.0f, "How to play", TextMain))
                page = 2;
            if (MenuSlotButton(2, buttonX, 544.0f, buttonW, 62.0f, "Exit", TextMain))
                closeRequested = true;
        }
        else
        {
            DrawUIText("OPERATIONS   /   01", 705, 202, 18, Gold);
            DrawUIText("Break the lockdown", 704, 242, 44, TextMain);
            DrawWrapped("The vault is open. Get your crew through ten security zones to the airfield.", 706, 310, 454, 23,
                TextMuted);

            if (Clicked(Button(706.0f, 415.0f, 450.0f, 60.0f, "Play", Gold)))
                page = 1;
            if (Clicked(Button(706.0f, 494.0f, 450.0f, 60.0f, "How to play", PanelLight)))
                page = 2;
            if (Clicked(Button(706.0f, 573.0f, 450.0f, 60.0f, "Exit", PanelLight)))
                closeRequested = true;
        }

        DrawUIText("SUBLEVEL  05    /    VAULT ACCESS", 189, 713, 17, Blue);
    }
}