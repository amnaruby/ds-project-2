#pragma once
#include "../backend/GraphAlgorithms.h"
enum class Input
{
    Choice,
    Dispatch,
    Vertex,
    Edge,
    Start,
    Schedule,
    Group,
    Route
};
struct Decision
{
    std::string prompt, hint;
    std::vector<std::string> labels;
    int expected = -1;
    AlgorithmState after;
    Input input = Input::Choice;
    int item = -1;
};
struct Attempt
{
    int level = 0, heat = 0, budget = 0, mistakes = 0, phase = 0;
    long long cost = 0;
    size_t cursor = 0;
    Graph graph;
    Result demo, player;
    AlgorithmState view;
    std::vector<Decision> decisions;
    IDs answers, route, walk;
    std::string feedback;
    bool wrong = false;
    int hints = 0, help = 0, retries = 0, bad = -1, removed = -1, road = -1;
    Values prior;
    IDs loop, available, groups;
    Result breadth, depth;
    std::string guidance;
    int suggestion() const;
    void hint();
    bool explore(int x);
    void open(int index, int start = -1);
    void openGraph(int index, Graph input, int start = -1);
    std::vector<int> checkpoints;
    int bellFrame = 0;
    bool reviewing() const
    {
        return level == 3 && cursor < checkpoints.size() && bellFrame < checkpoints[cursor];
    }
    void advanceReview(bool skip = false)
    {
        if (reviewing())
        {
            bellFrame = skip ? checkpoints[cursor] : bellFrame + 1;
            view = demo.states.at(bellFrame);
        }
    }
    int candidate = -1;
    bool submit(int choice);
    bool done() const
    {
        return cursor == decisions.size();
    }
    bool failed() const
    {
        return budget > 0 && heat >= budget;
    }
    bool valid() const;
    int stars() const;
    const Decision &next() const
    {
        return decisions.at(cursor);
    }

  private:
    void build(int start);
    void add(std::string prompt, std::string hint, std::vector<std::string> labels, int expected,
             const AlgorithmState &after, Input input = Input::Choice, int item = -1);
    void traversal();
    void routes();
    void trees(int start);
    GraphAlgorithms::UnionFind sets;
    void offerStreet(int edge = -1);
    void cheapestVertices();
    void network();
    void crossing();
    void search();
    long long residual(int u, int v, int &id) const;

  public:
    std::vector<IDs> shipments;
    IDs loads;
    Values hops;
    bool undoHop();
    void updateWalk();
};
int rating(bool valid, bool route, long long cost, long long optimum, int mistakes);
