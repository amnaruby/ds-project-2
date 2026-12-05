#include "AppState.h"
#include <iostream>

using namespace std;

namespace GUI
{
const int ScreenWidth = 1280;
const int ScreenHeight = 800;

const Color Background = {25, 31, 32, 255};
const Color Panel = {39, 48, 48, 255};
const Color PanelLight = {54, 65, 63, 255};
const Color TextMain = {244, 239, 227, 255};
const Color TextMuted = {177, 185, 175, 255};
const Color Gold = {228, 166, 101, 255};
const Color Blue = {103, 157, 157, 255};
const Color Teal = {104, 165, 142, 255};
const Color Green = {132, 180, 125, 255};
const Color Red = {202, 115, 99, 255};

Font UiFont = {};
bool customFontLoaded = false;
Texture2D menuBall = {};
bool menuBallLoaded = false;

Graph graph;
Result result;
int page = 0;
int mission = 0;
int stateIndex = 0;
int selectedVertex = -1;
int selectedEdge = -1;
int traversalMode = 0;
bool completed[10] = {};
bool validated = false;
bool passed = false;
bool closeRequested = false;
int mistakes = 0;
int heat = 0;

void InitializeUI()
{
    const char *fontPath = "C:/Windows/Fonts/trebuc.ttf";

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

const char *MissionNames[10] = {
    "Map the City", "Scout the Districts", "Fastest Escape", "Toll Trap", "Build the Tunnel",
    "Power the District", "Schedule the Heist", "Crew Assignment", "Find the Weak Point", "Escape Capacity"};

const char *ActNames[5] = {
    "ACT I  /  THE CITY", "ACT II  /  THE ROUTE", "ACT III  /  THE CREW",
    "ACT IV  /  THE PLAN", "ACT V  /  THE EXIT"};

const char *MissionBriefs[10] = {
    "Inspect the map representations. Vertex 1 has degree 3; check its neighbours and the matrix.",
    "Explore from the Vault, compare BFS and DFS, then inspect the disconnected districts and cycle.",
    "Use Dijkstra to find the least-cost escape route. All travel costs are non-negative.",
    "Use Bellman-Ford. Keep the negative toll unchanged and check for a reachable negative cycle.",
    "Build the least-cost tunnel network with Kruskal. Accepted streets form a spanning tree.",
    "Grow a minimum spanning tree from the Vault with Prim's algorithm.",
    "Order the heist tasks with Kahn's topological sort. Directed dependencies must come first.",
    "Assign the crew to two groups. A street joining equal-colour vertices is a conflict.",
    "Find the critical intersections and streets using discovery and low-link values.",
    "Send as much as possible through the capacity network and inspect the minimum cut."};

const char *AlgorithmNames[10] = {
    "Graph representations", "BFS / DFS / components", "Dijkstra", "Bellman-Ford",
    "Kruskal + Union-Find", "Prim", "Kahn topological sort", "Bipartite BFS",
    "Bridges + articulation", "Edmonds-Karp"};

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

    Rectangle shadow = {x, y + 5, width, height};
    Rectangle drawnRectangle = rectangle;

    if (hover)
    {
        drawnRectangle.y -= 3;
    }

    DrawRectangleRounded(shadow, 0.16f, 8, Color{8, 12, 13, 150});
    DrawRectangleRounded(drawnRectangle, 0.16f, 8, buttonColor);

    Color outline = {82, 95, 92, 255};

    if (hover)
    {
        outline = Gold;
    }

    DrawRectangleRoundedLinesEx(drawnRectangle, 0.16f, 8, hover ? 2.0f : 1.0f, outline);

    const Color bottomLine = hover ? Gold : Color{78, 91, 88, 255};
    DrawLine((int)drawnRectangle.x + 14, (int)(drawnRectangle.y + height - 5),
             (int)(drawnRectangle.x + width - 14), (int)(drawnRectangle.y + height - 5), bottomLine);

    Color textColor = TextMuted;
    if (enabled)
    {
        textColor = TextMain;
    }

    float labelSize = 22;
    const float textWidth = width - 28;

    while (labelSize > 15 && MeasureUIText(label, labelSize) > textWidth)
    {
        labelSize -= 1;
    }

    const int labelX = (int)(drawnRectangle.x + (width - MeasureUIText(label, labelSize)) / 2);
    const float labelHeight = MeasureUIHeight(label, labelSize);
    const int labelY = (int)(drawnRectangle.y + (height - labelHeight) / 2);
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
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), rectangle);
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
        page = 3;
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

void DrawHeader()
{
    DrawUIText("VAULT HEIST", 42, 28, 28, Gold);
    DrawUIText("THE ESCAPE NETWORK", 42, 61, 17, TextMuted);
    DrawLine(42, 100, 1238, 100, PanelLight);
}
}

