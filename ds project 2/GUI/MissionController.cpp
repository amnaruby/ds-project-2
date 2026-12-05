#include "AppState.h"
namespace GUI
{
bool details = false;
Attempt game;
Campaign campaign;
bool showingDemo = false, saveError = false;
int frame = 0, stars = 0;
void PrepareMission(int index)
{
    if (!campaign.unlocked(index))
        return;
    details = false;
    game.open(index);
    mission = index;
    graph = game.graph;
    frame = stars = 0;
    selectedVertex = selectedEdge = -1;
    showingDemo = passed = saveError = false;
    page = 3;
}
void RunAlgorithm()
{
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
    if (page != 3 || showingDemo || (!game.done() && !game.failed()))
        return;
    passed = ValidateMission();
    stars = passed ? game.stars() : 0;
    if (passed)
        saveError = !campaign.award(mission, stars, Campaign::location());
    page = 4;
}
} // namespace GUI
