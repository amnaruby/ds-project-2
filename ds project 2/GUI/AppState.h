#pragma once

#include "../backend/AlgorithmState.h"
#include "../backend/Graph.h"
#include <raylib.h>

namespace GUI
{
	extern const int ScreenWidth;
	extern const int ScreenHeight;
	extern Font UiFont;

	extern const Color Background;
	extern const Color Panel;
	extern const Color PanelLight;
	extern const Color TextMain;
	extern const Color TextMuted;
	extern const Color Gold;
	extern const Color Blue;
	extern const Color Teal;
	extern const Color Green;
	extern const Color Red;

	extern Graph graph;

	extern int page;
	extern int mission;

	extern int selectedVertex;
	extern int selectedEdge;

	extern bool passed;
	extern bool closeRequested;
	extern bool musicEnabled;

	extern const char* MissionNames[10];
	extern const char* ActNames[5];
	extern const char* MissionBriefs[10];
	extern const char* AlgorithmNames[10];
	extern const char* taskNames[];

	Rectangle Button(float x, float y, float width, float height, const char* label, Color fill, bool enabled = true);
	void DrawPanel(float x, float y, float width, float height, const char* heading);
#ifdef GAMEPLAY_SMOKE
	extern Vector2 testClick;
#endif
	bool Clicked(Rectangle rectangle);
	void InitializeUI();
	void ShutdownUI();
	void UpdateAudio();
	void ToggleMusic();
	void HandleBackNavigation();
	void DrawUIText(const char* text, int x, int y, int fontSize, Color color);
	void DrawMenuBall(int centerX, int centerY);
	void DrawMenuArrow(int centerX, int centerY);
	void DrawMenuArrow2(int centerX, int centerY);
	bool DrawMenuBackground();
	bool DrawCampaignBackground();
	bool DrawInstructionsBackground();
	float MeasureUIText(const char* text, float fontSize);
	float MeasureUIHeight(const char* text, float fontSize);
	void DrawWrapped(const char* text, int x, int y, int width, int fontSize, Color color);
	void DrawHeader();

	void DrawMainMenu();
	void DrawCampaign();
	void DrawInstructions();
	void DrawSettings();
	void DrawMission();
	void DrawResult();
	void DrawTraversalModeButtons();
	void DrawGraph(const AlgorithmState* state);
	void SelectGraphItem();
	void DrawStatePanel(const AlgorithmState* state);

	void PrepareMission(int index);
	void RunAlgorithm();
	bool ValidateMission();
}

#include "../gameplay/Attempt.h"
#include "../gameplay/Campaign.h"
namespace GUI
{
	extern Attempt game;
	extern Campaign campaign;
	extern AlgorithmState beforeAction;
	extern bool showingDemo, saveError, briefing;
	extern int frame, stars, chosen;
	extern double actionTime;
	void Finish();
}
namespace GUI
{
	extern bool details;
	Vector2 node(int id);
	Vector2 badge(int id);
	void Grid(int x, int y, int w, int h);
	void Vault(int x, int y, int r);
}