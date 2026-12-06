#include "Map.h"
#include "AppState.h"
#include <cmath>
#include <sstream>
#include <vector>
#include <iostream>
#include <string>

using namespace std;

namespace GUI
{
    const int ScreenWidth = 1280;
    const int ScreenHeight = 800;


    Font UiFont = {};
    bool customFontLoaded = false;
    Texture2D menuBall = {};
    bool menuBallLoaded = false;
    Texture2D menuArrow = {};
    bool menuArrowLoaded = false;
    Texture2D menuArrow2 = {};
    bool menuArrow2Loaded = false;
    Texture2D menuBackground = {};
    bool menuBackgroundLoaded = false;
    Texture2D campaignBackground = {};
    bool campaignBackgroundLoaded = false;
    Texture2D instructionsBackground = {};
    bool instructionsBackgroundLoaded = false;
    Music gameMusic = {};
    bool gameMusicLoaded = false;
    bool audioDeviceReady = false;
    bool musicEnabled = true;

    Graph graph;

    int page = 0;
    int mission = 0;

    int selectedVertex = -1;
    int selectedEdge = -1;

    bool passed = false;
    bool closeRequested = false;


    void InitializeUI()
    {
        string local="data/fonts/Geo-Regular.ttf";
        if(!FileExists(local.c_str()))local=string(GetApplicationDirectory())+"../../"+local;
        const char* fontPath=local.c_str();

        if (FileExists(fontPath))
        {
            UiFont = LoadFontEx(fontPath, 64, nullptr, 0);
            customFontLoaded = UiFont.texture.id != 0 && UiFont.texture.id != GetFontDefault().texture.id;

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

        string appDir = GetApplicationDirectory();
        Map::load();

        InitAudioDevice();
        audioDeviceReady = IsAudioDeviceReady();

        if (audioDeviceReady)
        {
            string musicPaths[] = {
                "data/game_audio.mp3",
                appDir + "../../data/game_audio.mp3"
            };

            for (const string& p : musicPaths)
            {
                if (FileExists(p.c_str()))
                {
                    gameMusic = LoadMusicStream(p.c_str());
                    gameMusicLoaded = gameMusic.stream.buffer != nullptr;
                    if (gameMusicLoaded)
                    {
                        gameMusic.looping = true;
                        SetMusicVolume(gameMusic, 0.55f);
                        if (musicEnabled)
                        {
                            PlayMusicStream(gameMusic);
                        }
                        cout << "Music loaded: " << p << endl;
                        break;
                    }
                }
            }

            if (!gameMusicLoaded)
                cout << "Music NOT loaded. AppDir: " << appDir << endl;
        }

        string ballPath = "GUI/assets/menu_ball.png";
        if (!FileExists(ballPath.c_str()))
            ballPath = appDir + "../../GUI/assets/menu_ball.png";

        if (FileExists(ballPath.c_str()))
        {
            menuBall = LoadTexture(ballPath.c_str());
            menuBallLoaded = menuBall.id != 0;
        }

        if (menuBallLoaded)
            SetTextureFilter(menuBall, TEXTURE_FILTER_BILINEAR);

        string bgPaths[] = {
            "data/background.png",
            appDir + "../../data/background.png",
            "data/background.jpg",
            appDir + "../../data/background.jpg"
        };

        for (const string& p : bgPaths)
        {
            if (FileExists(p.c_str()))
            {
                menuBackground = LoadTexture(p.c_str());
                menuBackgroundLoaded = menuBackground.id != 0;
                if (menuBackgroundLoaded)
                {
                    SetTextureFilter(menuBackground, TEXTURE_FILTER_BILINEAR);
                    cout << "Background loaded: " << p << endl;
                    break;
                }
            }
        }

        if (!menuBackgroundLoaded)
            cout << "Background NOT loaded. AppDir: " << appDir << endl;

        string campaignPaths[] = {
            "data/campaign.png",
            appDir + "../../data/campaign.png",
            "data/campaign.jpg",
            appDir + "../../data/campaign.jpg"
        };

        for (const string& p : campaignPaths)
        {
            if (FileExists(p.c_str()))
            {
                campaignBackground = LoadTexture(p.c_str());
                campaignBackgroundLoaded = campaignBackground.id != 0;
                if (campaignBackgroundLoaded)
                {
                    SetTextureFilter(campaignBackground, TEXTURE_FILTER_POINT);
                    cout << "Campaign background loaded: " << p << endl;
                    break;
                }
            }
        }

        if (!campaignBackgroundLoaded)
            cout << "Campaign background NOT loaded. AppDir: " << appDir << endl;

        string instructionsPaths[] = {
            "data/instructions.png",
            appDir + "../../data/instructions.png",
            "data/instructions.jpg",
            appDir + "../../data/instructions.jpg"
        };

        for (const string& p : instructionsPaths)
        {
            if (FileExists(p.c_str()))
            {
                instructionsBackground = LoadTexture(p.c_str());
                instructionsBackgroundLoaded = instructionsBackground.id != 0;
                if (instructionsBackgroundLoaded)
                {
                    SetTextureFilter(instructionsBackground, TEXTURE_FILTER_BILINEAR);
                    cout << "Instructions background loaded: " << p << endl;
                    break;
                }
            }
        }

        if (!instructionsBackgroundLoaded)
            cout << "Instructions background NOT loaded. AppDir: " << appDir << endl;

        string arrowPaths[] = {
            "data/arrow.png",
            appDir + "../../data/arrow.png"
        };

        for (const string& p : arrowPaths)
        {
            if (FileExists(p.c_str()))
            {
                menuArrow = LoadTexture(p.c_str());
                menuArrowLoaded = menuArrow.id != 0;
                if (menuArrowLoaded)
                {
                    SetTextureFilter(menuArrow, TEXTURE_FILTER_POINT);
                    cout << "Arrow loaded: " << p << endl;
                    break;
                }
            }
        }

        if (!menuArrowLoaded)
            cout << "Arrow NOT loaded. AppDir: " << appDir << endl;

        string arrow2Paths[] = {
            "data/arrow2.png",
            appDir + "../../data/arrow2.png"
        };

        for (const string& p : arrow2Paths)
        {
            if (FileExists(p.c_str()))
            {
                menuArrow2 = LoadTexture(p.c_str());
                menuArrow2Loaded = menuArrow2.id != 0;
                if (menuArrow2Loaded)
                {
                    SetTextureFilter(menuArrow2, TEXTURE_FILTER_POINT);
                    cout << "Arrow2 loaded: " << p << endl;
                    break;
                }
            }
        }

        if (!menuArrow2Loaded)
            cout << "Arrow2 NOT loaded. AppDir: " << appDir << endl;
    }

    void UpdateAudio()
    {
        if (gameMusicLoaded && musicEnabled)
        {
            UpdateMusicStream(gameMusic);
        }
    }

    void ToggleMusic()
    {
        musicEnabled = !musicEnabled;

        if (!gameMusicLoaded)
        {
            return;
        }

        if (musicEnabled)
        {
            if (IsMusicStreamPlaying(gameMusic))
            {
                ResumeMusicStream(gameMusic);
            }
            else
            {
                PlayMusicStream(gameMusic);
            }
        }
        else
        {
            PauseMusicStream(gameMusic);
        }
    }

    void ShutdownUI()
    {
        Map::unload();
        if (gameMusicLoaded)
        {
            StopMusicStream(gameMusic);
            UnloadMusicStream(gameMusic);
            gameMusicLoaded = false;
        }

        if (audioDeviceReady)
        {
            CloseAudioDevice();
            audioDeviceReady = false;
        }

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

        if (menuArrowLoaded)
        {
            UnloadTexture(menuArrow);
            menuArrowLoaded = false;
        }

        if (menuArrow2Loaded)
        {
            UnloadTexture(menuArrow2);
            menuArrow2Loaded = false;
        }

        if (menuBackgroundLoaded)
        {
            UnloadTexture(menuBackground);
            menuBackgroundLoaded = false;
        }

        if (campaignBackgroundLoaded)
        {
            UnloadTexture(campaignBackground);
            campaignBackgroundLoaded = false;
        }

        if (instructionsBackgroundLoaded)
        {
            UnloadTexture(instructionsBackground);
            instructionsBackgroundLoaded = false;
        }
    }

    void DrawUIText(const char* text, int x, int y, int fontSize, Color color)
    {
        const Vector2 position = { (float)x, (float)y };
        DrawTextEx(UiFont, text, position, (float)fontSize, 0.3f, color);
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

    void DrawMenuArrow(int centerX, int centerY)
    {
        if (menuArrowLoaded)
        {
            float size = 28.0f;
            Rectangle source = { 0.0f, 0.0f, (float)menuArrow.width, (float)menuArrow.height };
            Rectangle dest = { (float)centerX - size / 2.0f, (float)centerY - size / 2.0f, size, size };
            DrawTexturePro(menuArrow, source, dest, { 0.0f, 0.0f }, 0.0f, WHITE);
        }
        else
        {
            DrawUIText(">", centerX - 8, centerY - 13, 24, Gold);
        }
    }

    void DrawMenuArrow2(int centerX, int centerY)
    {
        if (menuArrow2Loaded)
        {
            float size = 28.0f;
            Rectangle source = { 0.0f, 0.0f, (float)menuArrow2.width, (float)menuArrow2.height };
            Rectangle dest = { (float)centerX - size / 2.0f, (float)centerY - size / 2.0f, size, size };
            DrawTexturePro(menuArrow2, source, dest, { 0.0f, 0.0f }, 0.0f, WHITE);
        }
        else
        {
            DrawUIText("<", centerX - 8, centerY - 13, 24, Gold);
        }
    }

    static void DrawCoverTexture(Texture2D tex)
    {
        float targetAspect = (float)ScreenWidth / (float)ScreenHeight;
        float texAspect = (float)tex.width / (float)tex.height;

        Rectangle source = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };

        if (texAspect > targetAspect)
        {
            float croppedW = tex.height * targetAspect;
            source.x = (tex.width - croppedW) * 0.5f;
            source.width = croppedW;
        }
        else if (texAspect < targetAspect)
        {
            float croppedH = tex.width / targetAspect;
            source.y = (tex.height - croppedH) * 0.5f;
            source.height = croppedH;
        }

        Rectangle dest = { 0.0f, 0.0f, (float)ScreenWidth, (float)ScreenHeight };
        DrawTexturePro(tex, source, dest, { 0.0f, 0.0f }, 0.0f, WHITE);
    }

    bool DrawMenuBackground()
    {
        if (!menuBackgroundLoaded)
        {
            return false;
        }

        DrawCoverTexture(menuBackground);
        DrawRectangle(0,0,ScreenWidth,ScreenHeight,Fade(Background,.54f));
        return true;
    }

    bool DrawCampaignBackground()
    {
        if (!campaignBackgroundLoaded)
        {
            return false;
        }

        DrawCoverTexture(campaignBackground);
        return true;
    }

    bool DrawInstructionsBackground()
    {
        if (!instructionsBackgroundLoaded)
        {
            return false;
        }

        DrawCoverTexture(instructionsBackground);
        return true;
    }

    float MeasureUIText(const char* text, float fontSize)
    {
        const Vector2 size = MeasureTextEx(UiFont, text, fontSize, 0.3f);
        return size.x;
    }

    float MeasureUIHeight(const char* text, float fontSize)
    {
        const Vector2 size = MeasureTextEx(UiFont, text, fontSize, 0.3f);
        return size.y;
    }

    const char* MissionNames[10] = { "Map the City",        "Scout the Districts", "Fastest Escape",     "Toll Trap",
                                    "Build the Tunnel",    "Power the District",  "Schedule the Heist", "Crew Assignment",
                                    "Find the Weak Point", "Escape Capacity" };

    const char* ActNames[5] = { "ACT I  /  THE CITY", "ACT II  /  THE ROUTE", "ACT III  /  THE CREW", "ACT IV  /  THE PLAN",
                               "ACT V  /  THE EXIT" };

    const char* MissionBriefs[10] = {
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
        "Send maximum flow from 0 to 5. Use shortest residual paths, exploring edges by ID." };

    const char* AlgorithmNames[10] = { "Graph representations", "BFS / DFS / components", "Dijkstra",
                                      "Bellman-Ford",          "Kruskal + Union-Find",   "Prim",
                                      "Kahn topological sort", "Bipartite BFS",          "Bridges + articulation",
                                      "Edmonds-Karp" };


    Rectangle Button(float x, float y, float width, float height, const char* label, Color fill, bool enabled)
    {
        Rectangle rectangle = { x, y, width, height };
        const int mouseX = GetMouseX();
        const int mouseY = GetMouseY();
        const bool hover = enabled && mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height;
        Color buttonColor = Background;

        if (enabled)
        {
            buttonColor = ColorIsEqual(fill,PanelLight)?Panel:fill;

            if (hover)
            {
                buttonColor = ColorIsEqual(fill,Gold)?Gold:Lavender;
            }
        }

        Color stroke = hover ? Gold : PanelLight;
        DrawRectangleRounded(rectangle, 0.19f, 8, buttonColor);
        DrawRectangleRoundedLinesEx(rectangle, 0.19f, 8, hover ? 2.f : 1.f, stroke);
        Color textColor = !enabled ? Disabled : ColorIsEqual(buttonColor,Panel)||ColorIsEqual(buttonColor,Background)?TextMain:Background;
        float labelSize = 22;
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

    void DrawPanel(float x, float y, float width, float height, const char* heading)
    {
        DrawRectangleRounded({ x, y, width, height }, 0.06f, 8, Panel);
        DrawRectangleRoundedLinesEx({x,y,width,height},.06f,8,2,PanelLight);
        DrawUIText(heading, (int)x + 20, (int)y + 13, 22, Gold);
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
        else if (page == 1 || page == 2 || page == 5)
        {
            page = 0;
        }
    }

    void FitText(const char* text,int x,int y,int width,int size,Color color){
        while(size>12 && MeasureUIText(text,float(size))>width)--size;
        DrawUIText(text,x,y,size,color);
    }
    // Measure the actual typeface before drawing in a fixed-height panel.
    void FitParagraph(const char* text,int x,int y,int width,int height,int size,Color color){
        vector<string> lines;
        for(;;--size){
            lines.clear();
            istringstream words(text);
            string word;
            while(words>>word){
                if(lines.empty()||MeasureUIText((lines.back()+" "+word).c_str(),float(size))>width)lines.push_back(word);
                else lines.back()+=" "+word;
            }
            if(int(lines.size())*(size+2)<=height+2||size<=13)break;
        }
        for(auto &line:lines){FitText(line.c_str(),x,y,width,size,color);y+=size+2;}
    }
    void DrawWrapped(const char* text, int x, int y, int width, int fontSize, Color color)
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
        Color grid = Fade(PanelLight,.19f);
        for (int i = x + 18; i < x + w; i += 36)
            DrawLine(i, y, i, y + h, grid);
        for (int j = y + 18; j < y + h; j += 36)
            DrawLine(x, j, x + w, j, grid);
    }
    void Vault(int x, int y, int r)
    {
        Vector2 c{ float(x), float(y) };
        for (int i = 0; i < 5; i++)
        {
            float a = float(r) * (1 - i * .105f);
            DrawRing(c, a - 3, a, 0, 360, 96, i == 2 ? Blue : PanelLight);
        }
        for (int i = 0; i < 60; i++)
        {
            float a = i * 6 * DEG2RAD;
            float l = i % 5 ? 0.92f : 0.86f;
            DrawLineEx({ x + r * l * cosf(a), y + r * l * sinf(a) }, { x + r * .97f * cosf(a), y + r * .97f * sinf(a) },
                i % 5 ? 1.f : 4.f, i % 5 ? Blue : Gold);
        }
        for (int i = 0; i < 3; i++)
        {
            float a = (i * 120 - 90) * DEG2RAD;
            DrawLineEx(c, { x + r * .46f * cosf(a), y + r * .46f * sinf(a) }, r * .06f, Gold);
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
        DrawUIText("SECURE CHANNEL     /     VH-02", 932, 43, 16, Blue);
        DrawLine(42, 100, 1238, 100, PanelLight);
    }
}
