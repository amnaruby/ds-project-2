#include "AppState.h"
#include <cstdio>
#include <iostream>

using namespace std;

namespace GUI
{
void DrawCampaign()
{
    DrawHeader();
    DrawUIText("CAMPAIGN MAP", 48, 122, 24, TextMain);
    DrawUIText("Clear a mission to unlock the next one.", 48, 153, 19, TextMuted);

    const int firstX = 48;
    const int firstY = 202;
    const int cardWidth = 224;
    const int gap = 14;

    for (int actIndex = 0; actIndex < 5; ++actIndex)
    {
        const int cardX = firstX + actIndex * (cardWidth + gap);
        DrawRectangleRounded({(float)cardX, (float)firstY, (float)cardWidth, 390}, 0.04f, 8, Panel);
        DrawWrapped(ActNames[actIndex], cardX + 14, firstY + 16, cardWidth - 28, 16, Gold);

        for (int missionSlot = 0; missionSlot < 2; ++missionSlot)
        {
            const int missionIndex = actIndex * 2 + missionSlot;
            const bool unlocked = missionIndex == 0 || completed[missionIndex - 1];
            char label[80];
            snprintf(label, sizeof(label), "%s", MissionNames[missionIndex]);

            Color missionColor = PanelLight;

            if (completed[missionIndex])
            {
                missionColor = Teal;
            }

            const float buttonX = (float)(cardX + 12);
            const float buttonY = (float)(firstY + 72 + missionSlot * 117);
            const Rectangle missionButton = Button(
                buttonX,
                buttonY,
                (float)(cardWidth - 24),
                86.0f,
                label,
                missionColor,
                unlocked);

            if (Clicked(missionButton) && unlocked)
            {
                PrepareMission(missionIndex);
            }

            DrawWrapped(AlgorithmNames[missionIndex], cardX + 22, firstY + 166 + missionSlot * 117, cardWidth - 44, 17, TextMuted);
        }
    }

    if (Clicked(Button(48, 650, 180, 48, "Back to menu", Panel)))
    {
        page = 0;
    }
}
}

