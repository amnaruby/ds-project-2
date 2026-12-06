#include "Map.h"
#include "AppState.h"
namespace GUI
{
bool details = false;
bool briefing = false;
double actionTime = -10;
AlgorithmState beforeAction;
int chosen = -1;
const char *taskNames[5] = {"Get keycard", "Restore power", "Unlock gate", "Call lift", "Extract crew"};
Attempt game;
Campaign campaign;
bool showingDemo = false, saveError = false;
int frame = 0, stars = 0;
void PrepareMission(int index)
{
    if (!campaign.unlocked(index))
        return;
    briefing = page != 3 && !(page == 4 && index == mission) && campaign.best[index] == 0;
    actionTime = -10;
    chosen = -1;
    beforeAction = {};
    details = false;
    game.open(index);
    Map::reset();
    mission = index;
    graph = game.graph;
    frame = stars = 0;
    selectedVertex = selectedEdge = -1;
    showingDemo = passed = saveError = false;
    page = 3;
}
void RunAlgorithm()
{
    actionTime = -10;
    showingDemo = !game.demo.states.empty();
    frame = 0;
    selectedVertex = selectedEdge = -1;
}
bool ValidateMission()
{
    return !showingDemo && game.level == mission && game.valid();
}
void Finish()
{
    if (briefing || page != 3 || showingDemo || (!game.done() && !game.failed()))
        return;
    passed = ValidateMission();
    stars = passed ? game.stars() : 0;
    if (passed)
        saveError = !campaign.award(mission, stars, Campaign::location());
    page = 4;
}
} // namespace GUI
