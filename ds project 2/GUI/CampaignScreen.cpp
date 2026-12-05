#include "AppState.h"
namespace GUI
{
    void DrawCampaign()
    {
        bool hasCustomBg = DrawCampaignBackground();

        if (hasCustomBg)
        {
            DrawRectangle(0, 0, ScreenWidth, ScreenHeight, { 12, 14, 22, 130 });
            DrawRectangle(0, 0, ScreenWidth, 104, { 15, 18, 26, 210 });
        }

        DrawHeader();

        int cleared = 0;
        for (int s : campaign.best)
            cleared += s > 0;

        if (hasCustomBg)
        {
            DrawRectangleRounded({ 36.0f, 122.0f, 1208.0f, 94.0f }, 0.08f, 8, { 18, 22, 32, 215 });
            DrawRectangleRoundedLinesEx({ 36.0f, 122.0f, 1208.0f, 94.0f }, 0.08f, 8, 1.5f, { 56, 65, 82, 220 });
        }

        DrawUIText("Escape plan", 48, 136, 37, TextMain);
        DrawUIText(TextFormat("%02d / 10    ZONES CLEARED", cleared), 977, 153, 18, Gold);
        DrawRectangle(48, 202, 1184, 4, PanelLight);
        DrawRectangle(48, 202, 1184 * cleared / 10, 4, Gold);

        const char* acts[] = { "Recon", "Escape routes", "Utilities", "Coordination", "Extraction" };
        for (int i = 0; i < 5; i++)
        {
            int x = 48 + i * 239;

            if (hasCustomBg)
            {
                DrawRectangleRounded({ float(x), 230.0f, 223.0f, 62.0f }, 0.12f, 6, { 18, 22, 32, 215 });
            }

            DrawUIText(TextFormat("ACT  0%d", i + 1), x + (hasCustomBg ? 10 : 0), 238, 16, Blue);
            DrawUIText(acts[i], x + (hasCustomBg ? 10 : 0), 264, 24, TextMain);

            for (int j = 0; j < 2; j++)
            {
                int k = 2 * i + j, y = 302 + 140 * j;
                bool open = campaign.unlocked(k);
                bool now = k == cleared;
                Rectangle card{ float(x), float(y), 223, 125 };
                bool hover = open && CheckCollisionPointRec(GetMousePosition(), card);

                Color cardFill = hasCustomBg ? (hover ? Color{ 34, 42, 56, 240 } : Color{ 20, 24, 34, 225 })
                    : (hover ? PanelLight : Panel);

                DrawRectangleRounded(card, .08f, 6, cardFill);
                if (hasCustomBg)
                {
                    DrawRectangleRoundedLinesEx(card, .08f, 6, hover ? 2.0f : 1.0f,
                        now || hover ? Gold : Color{ 60, 70, 88, 210 });
                }
                DrawRectangle(x, y, 223, 3, now || hover ? Gold : campaign.best[k] ? Teal : PanelLight);
                DrawUIText(TextFormat("%d.%d", i + 1, j + 1), x + 14, y + 16, 17, open ? Gold : TextMuted);
                DrawUIText(now ? "NEXT"
                    : open ? TextFormat("%d / 3 STARS", campaign.best[k])
                    : "LOCKED",
                    x + 100, y + 16, 15, now ? Gold : TextMuted);
                DrawWrapped(MissionNames[k], x + 14, y + 48, 196, 20, open ? TextMain : TextMuted);
                DrawUIText(AlgorithmNames[k], x + 14, y + 97, 14, Blue);
                if (open && Clicked(card))
                {
                    PrepareMission(k);
                    return;
                }
            }
        }

        if (hasCustomBg)
        {
            DrawRectangleRounded({ 36.0f, 588.0f, 760.0f, 38.0f }, 0.16f, 6, { 18, 22, 32, 215 });
        }

        DrawUIText("Clear a zone to unlock the next. Replay any open zone to improve your score.", 48, 596, 19, TextMuted);
        if (Clicked(Button(48, 675, 200, 52, "Main menu", PanelLight)))
            page = 0;
        if (Clicked(Button(930, 675, 297, 52, cleared == 10 ? "Replay finale" : "Continue", Gold)))
            PrepareMission(cleared == 10 ? 9 : cleared);
    }
}