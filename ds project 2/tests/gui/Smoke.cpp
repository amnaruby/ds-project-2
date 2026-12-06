#include "../../GUI/Map.h"
// Built only with /p:GameSmoke=true. Inject button coordinates at the UI hit-test boundary.
#include "../../GUI/AppState.h"
#include "../../backend/Validator.h"
#include <cstdlib>
#include <iostream>
#include <stdexcept>
using namespace GUI;
Vector2 GUI::testClick = {-1, -1};
void expect(bool ok, const char *why)
{
    if (!ok)
        throw std::runtime_error(why);
}
void draw(int x = -1, int y = -1)
{
    testClick = {(float)x, (float)y};
    BeginDrawing();
    ClearBackground(Background);
    ClearBackground(Background);
    switch (page)
    {
    case 0:
        DrawMainMenu();
        break;
    case 1:
        DrawCampaign();
        break;
    case 2:
        DrawInstructions();
        break;
    case 3:
        DrawMission();
        break;
    case 5:
        DrawSettings();
        break;
    case 4:
        DrawResult();
        break;
    }
    EndDrawing();
}
void play(int x)
{
    expect(!game.done(), "unexpected extra choice");
    if (game.next().input != Input::Choice && game.next().input != Input::Dispatch && game.next().input != Input::Group)
    {
        auto p = game.next().input == Input::Edge ? badge(x) : node(x);
        draw(int(p.x), int(p.y));
        return;
    }
    int width = 804 / (int)game.next().labels.size();
    draw(48 + width * x + width / 2, 672);
}
int main(int argc, char **argv)
{
    if (argc != 3)
        return 2;
    auto dir = std::filesystem::absolute(argv[2]);
    if (dir.filename() != "isolated-smoke")
        return 2;
    _wputenv_s(L"LOCALAPPDATA", dir.c_str());
    if (Campaign::location() != dir / "VaultHeist2" / "campaign.txt")
        return 3;
    std::filesystem::create_directories("localbuild/screens");
    std::filesystem::current_path("localbuild/screens");
    SetTraceLogLevel(LOG_ERROR);
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(ScreenWidth, ScreenHeight, "Vault Heist tests");
    if (!IsWindowReady())
        return 4;
    std::filesystem::current_path("../..");
    InitializeUI();
    if (!GUI::Map::ready())
    {
        std::cerr << "Character missing";
        return 8;
    }
    campaign.load(Campaign::location());
    try
    {
        draw();
        draw();
        TakeScreenshot("menu.png");
        expect(UiFont.texture.id != GetFontDefault().texture.id, "Limelight missing");
        draw(940, 535);
        draw();
        draw();
        expect(page == 5, "settings");
        TakeScreenshot("settings.png");
        draw(100, 670);
        draw(940, 465);
        draw();
        draw();
        TakeScreenshot("manual.png");
        expect(page == 2, "instructions");
        draw(100, 670);
        draw(940, 400);
        draw();
        draw();
        TakeScreenshot("campaign.png");
        expect(page == 1, "menu");
        if (std::string(argv[1]) == "first")
        {
            expect(!campaign.unlocked(1), "fresh save");
            draw(95, 460);
            expect(page == 1, "locked level");
            draw(95, 335);
            expect(briefing, "tutorial briefing");
            draw();
            draw();
            TakeScreenshot("briefing.png");
            draw(960, 620);
            expect(!briefing, "start mission");
            draw();
            draw();
            TakeScreenshot("tutorial.png");
            draw(550, 750);
            expect(page == 3 && !game.valid(), "early check");
            play(0);
            play(0);
            play(0);
            draw();draw();TakeScreenshot("incorrect.png");
            expect(page == 3 && game.mistakes == 3 && !game.failed(), "retry without heat");
            draw(399, 750);
            expect(page == 3 && !game.mistakes, "replay");
            for (int x : {1, 2, 1, 2}){play(x);if(game.cursor==2){draw();draw();TakeScreenshot("matrix.png");}}
            draw(555, 750);
            expect(page == 4 && passed && !saveError, "first clear");
            draw();
            draw();
            TakeScreenshot("result.png");
        }
        else
        {
            expect(campaign.best[0] == 3 && campaign.unlocked(1), "second process load");
            draw(95, 460);
            for (int i = 1; i < 10; i++)
            {
                expect(page == 3 && mission == i, "next mission");
                expect(briefing, "new mission briefing");
                draw();
                draw();
                if (i == 9)
                    TakeScreenshot("supply-brief.png");
                draw(950, 610);
                expect(!briefing, "briefing dismissed");
                draw(80, 750);
                expect(showingDemo, "run");
                for (size_t j = 0; j < game.demo.states.size() + 1; j++)
                    draw(255, 750);
                expect(frame == (int)game.demo.states.size() - 1, "last step");
                draw(555, 750);
                expect(page == 3 && !passed, "demo cannot clear");
                draw(100, 680);
                expect(!showingDemo, "resume");
                draw(395, 750);
                expect(!game.cursor && !game.mistakes, "restart");
                if (i == 2)
                {
                    for (int v : {0, 2, 1, 3, 4, 1, 4})
                        play(v);
                    expect(page == 4 && !passed && game.failed(), "route heat failure");
                    draw(985, 390);
                    expect(page == 3 && !game.heat, "retry after failure");
                    for (int v : {0, 2, 1, 3, 4, 1, 3, 4})
                        play(v);
                    draw(550, 755);
                    expect(page == 4 && stars == 2 && game.cost == 8, "near optimal result");
                    draw();
                    draw();
                    TakeScreenshot("two-stars.png");
                    draw(985, 390);
                    expect(!briefing && !game.heat, "replay after win");
                }
                draw(250, 755);
                expect(details, "details");
                draw();
                draw();
                TakeScreenshot(TextFormat("details%d.png", i + 1));
                draw();
                draw(250, 755);
                expect(!details, "summary");
                if (i == 9)
                {
                    play(0);
                    play(1);
                    draw(740, 749);
                    expect(game.walk == IDs{0}, "undo on map");
                    draw(395, 750);
                }
                for (auto e : graph.edges())
                {
                    auto a = badge(e.id);
                    for (auto other : graph.edges())
                        if (e.id < other.id)
                        {
                            auto b = badge(other.id);
                            expect(!CheckCollisionRecs({a.x - 34, a.y - 21, 68, 42}, {b.x - 34, b.y - 21, 68, 42}),
                                   "street hit boxes overlap");
                        }
                }
                if (i == 2)
                {
                    play(4);
                    expect(!Map::moving() && Map::destination() == 0, "invalid action moved courier");
                    draw(395, 750);
                    play(0);
                    play(2);
                    expect(Map::moving() && Map::destination() == 2, "courier should walk to district 2");
                    double start = GetTime();
                    bool captured = false;
                    while (Map::moving() && GetTime() - start < 4)
                    {
                        draw();
                        if (!captured && GetTime() - start > .55)
                        {
                            TakeScreenshot("walking.png");
                            captured = true;
                        }
                    }
                    expect(!Map::moving() && Map::destination() == 2, "courier did not arrive");
                    play(1);
                    start = GetTime();
                    while (GetTime() - start < .45)
                        draw();
                    TakeScreenshot("vertical.png");
                    expect(Map::destination() == 1, "upward travel");
                    draw(395, 750);
                    expect(!Map::moving() && Map::destination() == 0, "restart must reset courier");
                }
                int count = 0;
                while (!game.done() && count++ < 60)
                {
                    if (game.reviewing())
                    {
                        draw();
                        draw();
                        if (game.bellFrame == 3)
                            TakeScreenshot("relax.png");
                        draw(100, 670);
                        continue;
                    }
                    auto d = game.next();
                    int x = game.suggestion();
                    if (d.input == Input::Start)
                        x = 0;
                    if (d.input == Input::Schedule)
                        x = game.player.frontier.front();
                    if (d.input == Input::Group)
                        x = game.demo.color[d.item];
                    if (d.input == Input::Route)
                        x = game.demo.route(graph.size() - 1).at(game.route.size());
                    if (i == 1)
                        x = game.suggestion();
                    if (i == 9 && game.walk.size() == 2 && game.player.total == 0)
                    {
                        draw();
                        draw();
                        TakeScreenshot("route.png");
                    }
                    if (game.cursor == 1)
                    {
                        draw();
                        draw();
                        TakeScreenshot(TextFormat("mission%d.png", i + 1));
                    }
                    expect(x >= 0, "choice");
                    if (game.cursor == 1)
                    {
                        draw(960, 675);
                        draw(960, 675);
                        draw(960, 675);
                        expect(game.help == 3, "progressive hints");
                        if (i == 1)
                        {
                            draw();
                            draw();
                            TakeScreenshot("hint.png");
                        }
                    }
                    play(x);
                    expect(!game.mistakes, "bad button");
                }
                draw();
                draw(550, 755);
                expect(page == 4 && passed && !saveError && stars == 3, "validation");

                draw();
                draw();
                if (i == 2)
                    TakeScreenshot("compare.png");
                if (i == 9)
                    TakeScreenshot("delivery.png");
                if (i < 9)
                    draw(990, 315);
                else
                    draw(990, 460);
            }
            expect(page == 1 && campaign.best[9] == 3, "all cleared");
            draw(95, 335);
            expect(page == 3 && !briefing, "skip replay briefing");
            draw(910, 750);
            expect(briefing, "reopen briefing");
            draw(955, 613);
            expect(!briefing, "return to play");
            draw();
        }
        std::cout << "PASS " << argv[1] << "\n";
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << " mission " << mission << " step " << game.cursor << "\n";
        return 1;
    }
    ShutdownUI();
    CloseWindow();
    return 0;
}

