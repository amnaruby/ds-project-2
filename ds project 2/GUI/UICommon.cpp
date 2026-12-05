#include "AppState.h"
#include <cmath>
#include <iostream>

using namespace std;

namespace GUI
{
const int ScreenWidth = 1280;
const int ScreenHeight = 800;

const Color Background = {17, 19, 24, 255}, Panel = {27, 32, 41, 255}, PanelLight = {37, 45, 56, 255},
            TextMain = {241, 238, 231, 255}, TextMuted = {165, 172, 181, 255}, Gold = {242, 184, 75, 255},
            Blue = {110, 145, 181, 255}, Teal = {78, 170, 145, 255}, Green = Teal, Red = {201, 76, 85, 255};
Font UiFont = {};
bool customFontLoaded = false;
Texture2D menuBall = {};
bool menuBallLoaded = false;

Graph graph;

int page = 0;
int mission = 0;

int selectedVertex = -1;
int selectedEdge = -1;

bool passed = false;
bool closeRequested = false;

void InitializeUI()
{
    const char *fontPath = "C:/Windows/Fonts/segoeui.ttf";

    if (FileExists(fontPath))
    {
        UiFont = LoadFontEx(fontPath, 64, nullptr, 0);
        customFontLoaded = UiFont.texture.id != 0;

        if (customFontLoaded)
        {
            SetTextureFilter(UiFont.texture, TEXTURE_FILTER_BILINEAR);
            cout << "Font loaded." << endl;
        }
    }

    if (!customFontLoaded)
    {
        UiFont = GetFontDefault();
        cout << "Using the default font." << endl;
    }

    const char *ballPath = "GUI/assets/menu_ball.png";

    if (!FileExists(ballPath))
    {
        ballPath = TextFormat("%s../../GUI/assets/menu_ball.png", GetApplicationDirectory());
    }

    if (FileExists(ballPath))
    {
        menuBall = LoadTexture(ballPath);
        menuBallLoaded = menuBall.id != 0;
    }

    if (menuBallLoaded)
    {
        SetTextureFilter(menuBall, TEXTURE_FILTER_BILINEAR);
        cout << "Menu ball loaded." << endl;
    }
    else
    {
        cout << "Menu ball image not found; using a plain circle." << endl;
    }
}

void ShutdownUI()
{
    if (customFontLoaded)
    {
        UnloadFont(UiFont);
        customFontLoaded = false;
    }

    if (menuBallLoaded)
    {
        UnloadTexture(menuBall);
        menuBallLoaded = false;
    }
}

void DrawUIText(const char *text, int x, int y, int fontSize, Color color)
{
    const Vector2 position = {(float)x, (float)y};
    DrawTextEx(UiFont, text, position, (float)fontSize, 0.7f, color);
}

void DrawMenuBall(int centerX, int centerY)
{
    if (menuBallLoaded)
    {
        DrawTexture(menuBall, centerX - 16, centerY - 16, WHITE);
    }
    else
    {
        DrawCircle(centerX, centerY, 8, WHITE);
    }
}

float MeasureUIText(const char *text, float fontSize)
{
    const Vector2 size = MeasureTextEx(UiFont, text, fontSize, 0.7f);
    return size.x;
}

float MeasureUIHeight(const char *text, float fontSize)
{
    const Vector2 size = MeasureTextEx(UiFont, text, fontSize, 0.7f);
    return size.y;
}

const char *MissionNames[10] = {"Map the City",        "Scout the Districts", "Fastest Escape",     "Toll Trap",
                                "Build the Tunnel",    "Power the District",  "Schedule the Heist", "Crew Assignment",
                                "Find the Weak Point", "Escape Capacity"};

const char *ActNames[5] = {"ACT I  /  THE CITY", "ACT II  /  THE ROUTE", "ACT III  /  THE CREW", "ACT IV  /  THE PLAN",
                           "ACT V  /  THE EXIT"};

const char *MissionBriefs[10] = {
    "Inspect districts and streets. Answer all four questions.",
    "Explore from the Vault, compare BFS and DFS, then inspect the disconnected districts and cycle.",
    "Use Dijkstra to find the least-cost escape route. All travel costs are non-negative.",
    "Unlike Dijkstra, repeated passes can fix earlier distances after a negative toll. Check for a reachable negative "
    "cycle.",
    "Build the least-cost tunnel network with Kruskal. Accepted streets form a spanning tree.",
    "Start anywhere. Connect all districts at minimum cost. Break equal costs by lower edge ID.",
    "Order the heist tasks with Kahn's topological sort. Directed dependencies must come first.",
    "Assign the crew to two groups. A street joining equal-colour vertices is a conflict.",
    "Find the critical intersections and streets using discovery and low-link values.",
    "Send maximum flow from 0 to 5. Use shortest residual paths, exploring edges by ID."};

const char *AlgorithmNames[10] = {"Graph representations", "BFS / DFS / components", "Dijkstra",
                                  "Bellman-Ford",          "Kruskal + Union-Find",   "Prim",
                                  "Kahn topological sort", "Bipartite BFS",          "Bridges + articulation",
                                  "Edmonds-Karp"};

Rectangle Button(float x, float y, float width, float height, const char *label, Color fill, bool enabled)
{
    Rectangle rectangle = {x, y, width, height};
    const int mouseX = GetMouseX();
    const int mouseY = GetMouseY();
    const bool hover = enabled && mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height;
    Color buttonColor = PanelLight;

    if (enabled)
    {
        buttonColor = fill;

        if (hover)
        {
            buttonColor = ColorBrightness(fill, 0.14f);
        }
    }

    Color stroke = hover ? Gold : Color{56, 65, 77, 255};
    DrawRectangleRounded(rectangle, 0.19f, 8, buttonColor);
    DrawRectangleRoundedLinesEx(rectangle, 0.19f, 8, hover ? 2.f : 1.f, stroke);
    Color textColor = !enabled                                                   ? TextMuted
                      : fill.r == Gold.r || fill.r == Teal.r || fill.r == Blue.r ? Background
                                                                                 : TextMain;
    float labelSize = 20;
    const float textWidth = width - 28;

    while (labelSize > 15 && MeasureUIText(label, labelSize) > textWidth)
    {
        labelSize -= 1;
    }

    const int labelX = (int)(rectangle.x + (width - MeasureUIText(label, labelSize)) / 2);
    const float labelHeight = MeasureUIHeight(label, labelSize);
    const int labelY = (int)(rectangle.y + (height - labelHeight) / 2);
    DrawUIText(label, labelX, labelY, (int)labelSize, textColor);

    return rectangle;
}

void DrawPanel(float x, float y, float width, float height, const char *heading)
{
    DrawRectangleRounded({x, y, width, height}, 0.06f, 8, Panel);
    DrawUIText(heading, (int)x + 20, (int)y + 16, 20, Gold);
}

bool Clicked(Rectangle rectangle)
{
#ifdef GAMEPLAY_SMOKE
    return CheckCollisionPointRec(testClick, rectangle);
#else
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), rectangle);
#endif
}

void HandleBackNavigation()
{
    bool escapePressed = false;
    int pressedKey = GetKeyPressed();

    while (pressedKey != 0)
    {
        if (pressedKey == KEY_ESCAPE)
        {
            escapePressed = true;
        }

        pressedKey = GetKeyPressed();
    }

    if (!escapePressed)
    {
        return;
    }

    if (page == 3)
    {
        page = 1;
    }
    else if (page == 4)
    {
        page = 1;
    }
    else if (page == 1 || page == 2)
    {
        page = 0;
    }
}

void DrawWrapped(const char *text, int x, int y, int width, int fontSize, Color color)
{
    char line[512] = {};
    int lineLength = 0;
    int drawY = y;
    int textIndex = 0;

    while (text[textIndex])
    {
        while (text[textIndex] == ' ')
        {
            ++textIndex;
        }

        if (!text[textIndex])
        {
            break;
        }

        const int wordStart = textIndex;

        while (text[textIndex] && text[textIndex] != ' ')
        {
            ++textIndex;
        }

        const int wordLength = textIndex - wordStart;
        char nextLine[512] = {};
        int nextLength = 0;

        for (int index = 0; index < lineLength; ++index)
        {
            nextLine[nextLength++] = line[index];
        }

        if (nextLength > 0)
        {
            nextLine[nextLength++] = ' ';
        }

        for (int index = 0; index < wordLength && nextLength < 500; ++index)
        {
            nextLine[nextLength++] = text[wordStart + index];
        }

        nextLine[nextLength] = '\0';

        if (lineLength > 0 && MeasureUIText(nextLine, (float)fontSize) > width)
        {
            DrawUIText(line, x, drawY, fontSize, color);
            drawY += (int)MeasureUIHeight(line, (float)fontSize) + 4;
            nextLength = 0;

            for (int index = 0; index < wordLength && nextLength < 500; ++index)
            {
                nextLine[nextLength++] = text[wordStart + index];
            }

            nextLine[nextLength] = '\0';
        }

        lineLength = nextLength;

        for (int index = 0; index < lineLength; ++index)
        {
            line[index] = nextLine[index];
        }

        line[lineLength] = '\0';
    }

    if (lineLength > 0)
    {
        DrawUIText(line, x, drawY, fontSize, color);
    }
}

void Grid(int x, int y, int w, int h)
{
    Color grid = {36, 43, 54, 255};
    for (int i = x + 18; i < x + w; i += 36)
        DrawLine(i, y, i, y + h, grid);
    for (int j = y + 18; j < y + h; j += 36)
        DrawLine(x, j, x + w, j, grid);
}
void Vault(int x, int y, int r)
{
    Vector2 c{float(x), float(y)};
    for (int i = 0; i < 5; i++)
    {
        float a = float(r) * (1 - i * .105f);
        DrawRing(c, a - 3, a, 0, 360, 96, i == 2 ? Blue : PanelLight);
    }
    for (int i = 0; i < 60; i++)
    {
        float a = i * 6 * DEG2RAD;
        float l = i % 5 ? 0.92f : 0.86f;
        DrawLineEx({x + r * l * cosf(a), y + r * l * sinf(a)}, {x + r * .97f * cosf(a), y + r * .97f * sinf(a)},
                   i % 5 ? 1.f : 4.f, i % 5 ? Blue : Gold);
    }
    for (int i = 0; i < 3; i++)
    {
        float a = (i * 120 - 90) * DEG2RAD;
        DrawLineEx(c, {x + r * .46f * cosf(a), y + r * .46f * sinf(a)}, r * .06f, Gold);
    }
    DrawRing(c, r * .42f, r * .47f, 0, 360, 80, Gold);
    DrawCircle(x, y, r * .13f, PanelLight);
    DrawCircle(x, y, r * .07f, Gold);
}
void DrawHeader()
{
    DrawRectangle(42, 32, 6, 43, Gold);
    DrawUIText("VAULT HEIST", 65, 25, 29, TextMain);
    DrawUIText("THE ESCAPE NETWORK", 66, 60, 15, Gold);
    DrawUIText("SECURE CHANNEL     /     VH-02", 968, 43, 16, Blue);
    DrawLine(42, 100, 1238, 100, PanelLight);
}
} // namespace GUI
