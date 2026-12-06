#include "Attempt.h"
#include "../backend/GraphAlgorithms.h"
#include "../backend/ReferenceGraphs.h"
#include "../backend/Validator.h"
#include <algorithm>
#include <numeric>
using namespace std;
using namespace GraphAlgorithms;
namespace
{
const vector<vector<IDs>> options = {{{0}, {1}, {2}, {4}}, {{0, 2, 4}, {0, 3}, {0, 2, 3}}, {{1}, {0}}, {{4}, {6}, {5}}};
const char *questions[] = {"Which vertex has degree 3?", "Which districts directly touch vertex 1?",
                           "Is there a direct street from 0 to 3?", "How many streets are in the edge list?"};
const char *mapHints[] = {
    "Degree counts streets touching a district.", "Read every entry in row 1 of the adjacency list.",
    "Look at row 0, column 3. Zero means no street.", "Count each street once, even though both endpoints list it."};
bool has(const IDs &ids, int v)
{
    return find(ids.begin(), ids.end(), v) != ids.end();
}
vector<string> numbers(int n, string prefix = "")
{
    vector<string> labels;
    for (int i = 0; i < n; i++)
        labels.push_back(prefix + to_string(i));
    return labels;
}
} // namespace
void Attempt::add(string p, string h, vector<string> labels, int answer, const AlgorithmState &s, Input input, int item)
{
    decisions.push_back({p, h, labels, answer, s, input, item});
}
void Attempt::open(int index, int start)
{
    openGraph(index, referenceGraph(index + 1), start);
}
void Attempt::openGraph(int index, Graph input, int start)
{
    *this = Attempt();
    level = index;
    graph = std::move(input);
    build(start);
}
void Attempt::build(int start)
{
    auto vertices = numbers(graph.size());
    switch (level)
    {
    case 0:
        for (int q = 0; q < 4; q++)
        {
            vector<string> labels;
            int right = -1;
            for (auto &a : options[q])
            {
                string text;
                for (int v : a)
                    text += to_string(v) + " ";
                if (Validator::mapAnswer(graph, q, a))
                    right = (int)labels.size();
                labels.push_back(q == 2 ? (a.front() ? "Yes" : "No") : text);
            }
            add("Question " + to_string(q + 1) + " of 4   /   " + questions[q], mapHints[q], labels, right, view);
        }
        break;
    case 1:
        traversal();
        break;
    case 2:
    case 3:
        routes();
        break;
    case 4:
    case 5:
        trees(start);
        break;
    case 6:
        demo = kahn(graph);
        player.indegree = demo.states.front().indegree;
        player.frontier = demo.states.front().frontier;
        view = player;
        for (int i = 0; i < graph.size(); i++)
            add("Tap any open task to schedule it.", "Only unused tasks with no remaining prerequisites are ready.",
                vertices, -1, view, Input::Schedule);
        break;
    case 7: {
        demo = bipartite(graph);
        player.color.assign(graph.size(), -1);
        view = player;
        for (auto &s : demo.states)
            if (s.event == "Colour neighbors")
                add("Assign district " + to_string(s.vertex) + " to a crew.",
                    "Adjacent districts must differ. Either starting group works.", {"A", "B"}, -1, s, Input::Group,
                    s.vertex);
        break;
    }
    case 8: {
        demo = critical(graph);
        view = demo;
        view.points.clear();
        view.bridges.clear();
        view.event = "DFS complete";
        view.vertex = -1;
        for (size_t i = 0; i < demo.points.size(); i++)
            add("Find a district whose removal splits the map.",
                "Look for a junction with no detour. Tap to test removal.", vertices, -1, view, Input::Vertex);
        for (size_t i = 0; i < demo.bridges.size(); i++)
            add("Find a street with no detour.", "A bridge is the only road between two parts of the map.",
                numbers((int)graph.edges().size()), -1, view, Input::Edge);
        break;
    }
    case 9:
        network();
        break;
    }
}
void Attempt::traversal()
{
    auto vertices = numbers(graph.size());
    auto b = bfs(graph, 0), d = dfs(graph, 0);
    demo = components(graph);
    view.frontier = {0};
    for (int i = 0; i < (int)b.order.size(); i++)
        add("Tap an open district. Explore nearby streets first.",
            "Explore nearby districts first. Neighbours discovered together can swap places.", vertices, -1, {},
            Input::Vertex, 0);
    for (int i = 0; i < (int)d.order.size(); i++)
        add("Follow a street to a new district.",
            "Go deeper until you run out of streets. Then return to the last fork.", vertices, -1, {}, Input::Vertex,
            1);
    for (int i = 1; i < demo.components; i++)
        add("Tap a district in another unscanned group.", "Look for a group with no road back to 0.", vertices, -1, {},
            Input::Vertex, 2);
    if (demo.cycle)
        add("Trace a loop from 0 back to 0.", "Take at least three different streets. Do not turn straight back.",
            vertices, -1, {}, Input::Vertex, 3);
    for (auto r : {&breadth, &depth})
    {
        r->parent.assign(graph.size(), -1);
        r->parentEdge = r->parent;
        r->distance.assign(graph.size(), INF);
        r->distance[0] = 0;
    }
    breadth.frontier = {0};
    available = {0};
    demo.states.insert(demo.states.begin(), d.states.begin(), d.states.end());
    demo.states.insert(demo.states.begin(), b.states.begin(), b.states.end());
    for (size_t i = 0; i < b.states.size(); i++)
        demo.states[i].event = "BFS " + demo.states[i].event;
    for (size_t i = b.states.size(); i < b.states.size() + d.states.size(); i++)
        demo.states[i].event = "DFS " + demo.states[i].event;
}
void Attempt::routes()
{
    demo = level == 2 ? dijkstra(graph, 0) : bellmanFord(graph, 0);
    view = demo.states.front();
    if (level == 2)
    {
        if (demo.distance.back() == INF)
            throw invalid_argument("Route mission needs a reachable airfield");
        budget = int((3 * demo.distance.back() + 1) / 2 + 2);
        static_cast<AlgorithmState &>(player) = view;
        cheapestVertices();
        for (size_t i = 0; i < demo.order.size(); i++)
            add("Tap an unsettled district with the lowest cost.",
                "Ignore settled districts and unknown costs. Equal lowest prices are both valid.",
                numbers(graph.size()), -1, {}, Input::Vertex);
    }
    else
    {
        budget = 11;
        // Pause before one useful relaxation, then compare complete passes.
        int focus = -1, first = -1, last = -1;
        for (int i = 1; i < (int)demo.states.size(); i++)
        {
            auto &s = demo.states[i];
            if (s.event == "Relax" && s.pass == 1 && (focus < 0 || graph.edges()[s.edge].weight < 0))
                focus = i;
            if (s.event == "Pass complete")
            {
                if (first < 0)
                    first = i;
                last = i;
            }
        }
        if (focus > 0)
        {
            auto &s = demo.states[focus];
            auto e = graph.edges()[s.edge];
            checkpoints.push_back(focus - 1);
            add("Pass 1   /   Can E" + to_string(e.id) + " lower the cost to " + to_string(s.vertex) + "?",
                "Add the toll to the starting price. Update only if the result is lower.", {"Keep", "Update"}, 1, s,
                Input::Choice, e.id);
        }
        if (last > first && first >= 0)
        {
            auto &s = demo.states[last];
            int previous = last - 1;
            while (previous > first && demo.states[previous].event != "Pass complete")
                --previous;
            prior = demo.states[previous].distance;
            checkpoints.push_back(last);
            add("Pass " + to_string(s.pass) + "   /   Did any cost fall this time?",
                "Compare the prices before and after this pass.", {"No", "Yes"}, prior != s.distance, s);
        }
        checkpoints.push_back((int)demo.states.size() - 1);
        add("Is there a negative cycle reachable from 0?",
            "After V-1 passes, a further drop on a reachable street proves a negative cycle.", {"No", "Yes"},
            demo.cycle, demo);
        if (demo.cycle)
            return;
    }
    route = {0};
    add("Trace the escape route. Tap the next district toward " + to_string(graph.size() - 1) + ".",
        "Use the arrows. Work back from the airfield using the parents in Details.", numbers(graph.size()), -1, demo,
        Input::Route);
}
void Attempt::cheapestVertices()
{
    available.clear();
    long long best = INF;
    for (int v = 0; v < graph.size(); ++v)
    {
        auto costHere = player.distance[v];
        if (costHere == INF || has(player.order, v))
            continue;
        if (costHere < best)
        {
            available.clear();
            best = costHere;
        }
        if (costHere == best)
            available.push_back(v);
    }
}
void Attempt::offerStreet(int edge)
{
    if (view.frontier.empty() || player.selected.size() + 1 == graph.vertices().size())
    {
        view.edge = -1;
        candidate = -1;
        available.clear();
        return;
    }
    available.clear();
    int price = graph.edges()[view.frontier.front()].weight;
    for (int id : view.frontier)
        if (graph.edges()[id].weight == price)
            available.push_back(id);
    if (edge < 0 && available.size() > 1)
    {
        candidate = view.edge = -1;
        add("Choose any remaining street costing " + to_string(price) + ".",
            "Compare the costs after the slash. Any cheapest street can go first.",
            numbers((int)graph.edges().size(), "E"), -1, view, Input::Edge);
        return;
    }
    candidate = view.edge = edge < 0 ? available.front() : edge;
    auto e = graph.edges()[candidate];
    bool join = sets.root(e.from) != sets.root(e.to);
    add("E" + to_string(candidate) + "   /   Connect two groups or skip a loop?",
        "Connect different groups. Skip a street if its ends already share a group.", {"Skip", "Connect"}, join, view);
}
void Attempt::trees(int start)
{
    demo = level == 4 ? kruskal(graph) : prim(graph, max(0, start));
    if (level == 5 && start < 0)
    {
        add("Choose any starting district.", "Prim grows one tree from your chosen district.", numbers(graph.size()),
            -1, {}, Input::Start);
        return;
    }
    view = demo.states.front();
    auto edges = numbers((int)graph.edges().size(), "E");
    if (level == 4)
    {
        sets = UnionFind(graph.size());
        offerStreet();
        return;
    }
    for (auto &s : demo.states)
        if (s.edge >= 0)
            add("Tap a cheapest street to a new district.",
                "One end must be powered and the other dark. Compare the crossing costs.", edges, -1, s, Input::Edge);
    crossing();
}
void Attempt::crossing()
{
    available.clear();
    long long best = INF;
    for (auto e : graph.edges())
        if (has(view.order, e.from) != has(view.order, e.to))
        {
            if (e.weight < best)
            {
                available.clear();
                best = e.weight;
            }
            if (e.weight == best)
                available.push_back(e.id);
        }
}
void Attempt::network()
{
    demo = maxFlow(graph, 0, graph.size() - 1);
    player.flow.resize(graph.edges().size());
    search();
}
long long Attempt::residual(int u, int v, int &id) const
{
    for (auto e : graph.edges())
    {
        if (e.from == u && e.to == v && player.flow[e.id] < e.capacity)
        {
            id = e.id;
            return e.capacity - player.flow[id];
        }
        if (e.to == u && e.from == v && player.flow[e.id] > 0)
        {
            id = e.id;
            return player.flow[id];
        }
    }
    return 0;
}
void Attempt::search()
{
    // Enumerate the shortest residual routes on this small network using backend BFS layers.
    int sink = graph.size() - 1;
    Graph g(graph.size(), true);
    for (auto e : graph.edges())
    {
        if (player.flow[e.id] < e.capacity)
            g.addEdge(e.from, e.to);
        if (player.flow[e.id] > 0)
            g.addEdge(e.to, e.from);
    }
    auto b = bfs(g, 0, false);
    Graph reverseGraph(graph.size(), true);
    for (auto e : g.edges())
        reverseGraph.addEdge(e.to, e.from);
    hops = bfs(reverseGraph, sink, false).distance;
    walk.clear();
    view = player;
    view.event = "Residual search";
    if (b.distance[sink] == INF)
    {
        player.sourceSide = b.order;
        for (auto e : graph.edges())
            if (has(b.order, e.from) && !has(b.order, e.to))
            {
                player.selected.push_back(e.id);
                player.cutCapacity += e.capacity;
            }
        add("Can another shipment reach 5?", "Check if any open path still reaches the airfield.", {"No", "Yes"}, 0,
            player);
        return;
    }
    add("Start a shipment. Click the Vault at 0.",
        "The supplies always leave district 0. Follow arrows with room left.", numbers(graph.size()), 0, view,
        Input::Vertex);
    updateWalk();
}
// A move on any shortest residual path reduces the remaining BFS distance by one.
void Attempt::updateWalk()
{
    view = player;
    view.event = "Plan shipment";
    view.path = walk;
    available.clear();
    auto &d = decisions[cursor];
    if (walk.empty())
    {
        available = {0};
        d.prompt = "Click the Vault at 0 to start a shipment.";
        return;
    }
    int u = walk.back();
    view.vertex = u;
    d.prompt = "From " + to_string(u) + ", tap the next district. " + to_string(hops[u]) +
               (hops[u] == 1 ? " street left to reach 5." : " streets left to reach 5.");
    d.hint = "Follow a street with room left. Take the fewest streets to 5. A reverse move can redirect sent units.";
    for (int v = 0; v < graph.size(); v++)
    {
        int id = -1;
        if (hops[v] == hops[u] - 1 && residual(u, v, id) > 0)
            available.push_back(v);
    }
}
bool Attempt::undoHop()
{
    if (level != 9 || failed() || done() || walk.empty())
        return false;
    while (next().input != Input::Vertex)
    {
        decisions.pop_back();
        --cursor;
    }
    walk.pop_back();
    updateWalk();
    help = retries = 0;
    bad = -1;
    wrong = false;
    guidance.clear();
    feedback = "Last stop removed. Nothing has shipped yet.";
    return true;
}
bool Attempt::submit(int x)
{
    if (done() || failed() || x < 0 || x >= (int)next().labels.size())
        return false;
    const auto &d = next();
    bool ok = x == d.expected;
    auto reject = [&](string why) {
        wrong = true;
        guidance.clear();
        feedback = "Try again. " + why;
        mistakes++;
        if (++retries >= 2)
            feedback = "Same rule: " + why + " Use Hint for the next move.";
        bad = x;
        return false;
    };
    if (level == 9)
    {
        if (d.input == Input::Vertex)
        {
            if (!has(available, x))
            {
                if (walk.empty())
                    return reject("Start at the Vault, district 0.");
                int id = -1;
                if (has(walk, x))
                    return reject("That would revisit a district. Use Undo to change your route.");
                if (!residual(walk.back(), x, id))
                    return reject("No space in that direction. Check the arrows and remaining capacity.");
                return reject("That detour adds extra streets. Find a shorter way to 5.");
            }
            walk.push_back(x);
            if (x != graph.size() - 1)
            {
                updateWalk();
                feedback = "Route started. The labels show used units / total capacity.";
                if (walk.size() > 1)
                    feedback = "District " + to_string(x) + " added. Keep the route as short as possible.";
                wrong = false;
                help = retries = 0;
                bad = -1;
                guidance.clear();
                return true;
            }
            available.clear();
            view.vertex = x;
            view.path = walk;
            view.bottleneck = INF;
            int id = -1;
            int cap = 0;
            for (auto e : graph.edges())
                cap = max(cap, e.capacity);
            for (size_t i = 1; i < walk.size(); i++)
            {
                auto room = residual(walk[i - 1], walk[i], id);
                if (room < view.bottleneck)
                {
                    view.edge = id;
                    view.bottleneck = room;
                }
            }
            cursor++;
            auto labels = numbers(cap + 1);
            labels.erase(labels.begin());
            add("How many units fit through the narrowest street?",
                "Subtract used flow from capacity. The smallest space limits the whole shipment.", labels,
                (int)view.bottleneck - 1, view);
            feedback = "Route marked. The amber street limits this shipment.";
        }
        else
        {
            if (!ok)
                return reject(d.hint);
            cursor++;
            if (!walk.empty() && d.input != Input::Dispatch)
            {
                feedback = "Correct. The tightest street has room for " + to_string(view.bottleneck) + " units.";
                add("Ready to dispatch this shipment?",
                    "Send the load to reserve capacity on every street in your route.",
                    {"Send " + to_string(view.bottleneck) + (view.bottleneck == 1 ? " unit" : " units")}, 0, view,
                    Input::Dispatch);
            }
            else if (!walk.empty())
            {
                int load = (int)view.bottleneck;
                shipments.push_back(walk);
                loads.push_back(load);
                for (size_t i = 1; i < walk.size(); i++)
                {
                    int id = -1;
                    residual(walk[i - 1], walk[i], id);
                    player.flow[id] += graph.edges()[id].from == walk[i - 1] ? load : -load;
                }
                player.total += load;
                feedback = to_string(load) + " delivered. Reverse capacity lets you redirect earlier shipments.";
                search();
            }
            else
            {
                view = player;
                feedback = "No path remains. The cut capacity equals your flow.";
            }
        }
        wrong = false;
        help = retries = 0;
        bad = -1;
        guidance.clear();
        return true;
    }
    if (level == 8)
    {
        bool vertex = d.input == Input::Vertex;
        auto &picks = vertex ? player.points : player.bridges;
        if (has(picks, x))
            return reject("Already secured. Try a different location.");
        removed = vertex ? x : -1;
        road = vertex ? -1 : x;
        Graph test(graph.size());
        for (auto e : graph.edges())
            if (e.from != removed && e.to != removed && e.id != road)
                test.addEdge(e.from, e.to);
        auto split = components(test, false);
        groups = split.component;
        if (vertex)
            for (auto &group : groups)
                if (group > split.component[removed])
                    group--;
        if (split.components - int(vertex) <= components(graph, false).components)
            return reject("The remaining districts still connect. Look for a place with no detour.");
        picks.push_back(x);
        ok = true;
    }
    if (level == 5 && d.input == Input::Edge)
        ok = has(available, x);
    if (d.input == Input::Start)
    {
        int count = hints;
        openGraph(level, graph, x);
        hints = count;
        feedback = "Start chosen. Grow the tree across its boundary.";
        return true;
    }
    if (level == 0)
        ok = Validator::mapAnswer(graph, (int)cursor, options[cursor][x]);
    if (level == 1)
    {
        if (!explore(x))
            return reject(d.hint);
        return true;
    }
    if (level == 2 && d.input == Input::Vertex)
    {
        if (has(player.order, x))
            return reject("Already settled. Choose a district outside the settled set.");
        if (!has(available, x))
            return reject("A lower known cost is available. Unknown prices cannot be settled.");
        player.order.push_back(x);
        player.vertex = x;
        player.edge = -1;
        player.event = "Settled";
        feedback = "Settled " + to_string(x) + " at cost " + to_string(player.distance[x]) + ".";
        for (auto arc : graph.neighbors(x))
        {
            long long price = player.distance[x] + graph.edges()[arc.id].weight;
            if (price >= player.distance[arc.to])
                continue;
            player.distance[arc.to] = price;
            player.parent[arc.to] = x;
            player.parentEdge[arc.to] = arc.id;
            player.edge = arc.id;
            feedback += " " + to_string(arc.to) + " now costs " + to_string(price) + ".";
        }
        cheapestVertices();
        view = player;
        cursor++;
        if (next().input == Input::Route)
            view.path = route;
        wrong = false;
        help = retries = 0;
        bad = -1;
        guidance.clear();
        return true;
    }
    if (level == 4)
    {
        if (d.input == Input::Edge)
        {
            if (!has(available, x))
                return reject("Choose an unused street with the lowest remaining cost.");
            cursor++;
            offerStreet(x);
            feedback = "Compare the group numbers at the two ends.";
        }
        else
        {
            auto e = graph.edges()[candidate];
            bool join = sets.root(e.from) != sets.root(e.to);
            if (x != int(join))
                return reject(join ? "These groups are separate. Connect them."
                                   : "These districts already share a group. Skip this loop.");
            if (join)
            {
                sets.join(e.from, e.to);
                player.selected.push_back(e.id);
                player.total += e.weight;
            }
            else
                player.rejected.push_back(e.id);
            view.frontier.erase(find(view.frontier.begin(), view.frontier.end(), e.id));
            for (int v = 0; v < graph.size(); v++)
                view.component[v] = sets.root(v);
            view.selected = player.selected;
            view.rejected = player.rejected;
            view.total = player.total;
            view.event = join ? "Connected" : "Cycle skipped";
            feedback = join ? "Joined the groups. The new links share a root."
                            : "Skipped. The endpoints were already connected.";
            cursor++;
            offerStreet();
        }
        wrong = false;
        help = retries = 0;
        bad = -1;
        guidance.clear();
        return true;
    }
    if (d.input == Input::Schedule)
    {
        if (!has(player.frontier, x))
            return reject(d.hint);
        player.order.push_back(x);
        player.vertex = x;
        for (auto a : graph.neighbors(x))
            player.indegree[a.to]--;
        player.frontier.clear();
        for (int v = 0; v < graph.size(); v++)
            if (!player.indegree[v] && !has(player.order, v))
                player.frontier.push_back(v);
        player.event = "Scheduled";
        ok = true;
    }
    if (d.input == Input::Group)
    {
        for (auto a : graph.neighbors(d.item))
            if (player.color[a.to] == x)
                return reject("Conflict with district " + to_string(a.to) + ". Neighbours need opposite crews.");
        player.color[d.item] = x;
        player.vertex = d.item;
        player.frontier = d.after.frontier;
        player.event = "Assigned";
        ok = true;
    }
    if (d.input == Input::Route)
    {
        if (has(route, x))
            return reject("Use a simple path without repeated districts.");
        int id = -1;
        for (auto a : graph.neighbors(route.back()))
            if (a.to == x)
                id = a.id;
        if (id < 0)
            return reject("There is no outgoing street to that district.");
        auto e = graph.edges()[id];
        cost += e.weight;
        heat += level == 2 ? e.weight : 2;
        route.push_back(x);
        view.path = route;
        view.selected.push_back(id);
        view.edge = id;
        view.vertex = x;
        wrong = false;
        bad = -1;
        help = retries = 0;
        guidance.clear();
        feedback = "Street committed. Route cost " + to_string(cost) + ".";
        if (x == graph.size() - 1)
            cursor++;
        return true;
    }
    if (!ok)
        return reject(d.hint);
    wrong = false;
    help = retries = 0;
    bad = -1;
    guidance.clear();
    feedback = "Correct. " + d.hint;
    if (level == 0)
    {
        const char *why[] = {"Three incident streets give vertex 1 degree 3.", "Row 1 lists districts 0, 2 and 3.",
                             "Matrix entry [0][3] is zero. No direct street.",
                             "Each undirected street appears once. There are five."};
        feedback = string("Correct. ") + why[cursor];
    }
    if (level == 5)
        player.selected.push_back(x);
    answers.push_back(x);
    if (level == 5)
    {
        auto e = graph.edges()[x];
        int v = has(view.order, e.from) ? e.to : e.from;
        view.order.push_back(v);
        view.selected.push_back(x);
        view.total += e.weight;
        view.vertex = v;
        view.edge = x;
        crossing();
    }
    else
        view = d.after;
    cursor++;
    if (level == 8)
        feedback = "Removal splits the network. Dashed streets are offline for this test only.";
    if (level == 3)
    {
        bellFrame = checkpoints.at(cursor - 1) + (d.item >= 0);
        if (d.item >= 0)
            feedback = "A cheaper route replaces the old price. Continue the sweep.";
        else if (d.after.event == "Pass complete")
            feedback = x ? "Prices fell. Check whether another pass can still improve them."
                         : "No changes. One last scan checks for a reachable negative cycle.";
        else
            feedback = x ? "A reachable negative cycle prevents a finite minimum."
                         : "No reachable negative cycle. Now trace your route.";
    }
    if (level == 6)
        feedback = "Task " + to_string(x) + " done. A task opens when its last dependency clears.";
    if (level == 7)
        feedback = "Crew assigned. Its neighbours must use the other team.";
    if (level == 6 || level == 7)
        view = player;
    if (level == 8)
    {
        view.points = player.points;
        view.bridges = player.bridges;
    }
    if (level == 5)
    {
        player.total = 0;
        for (int id : player.selected)
            player.total += graph.edges()[id].weight;
    }
    if (!done() && next().input == Input::Route)
        view.path = route;
    return true;
}
bool Attempt::valid() const
{
    if (!done() || failed() || decisions.empty())
        return false;
    switch (level)
    {
    case 0:
        if (answers.size() != 4)
            return false;
        for (int i = 0; i < 4; i++)
            if (!Validator::mapAnswer(graph, i, options[i].at(answers[i])))
                return false;
        return true;
    case 1:
        return Validator::traversal(graph, 0, breadth, true) && Validator::traversal(graph, 0, depth, false) &&
               Validator::districts(graph, player) &&
               (!demo.cycle || (loop.size() >= 4 && loop.front() == loop.back()));
    case 2:
        return Validator::shortest(graph, 0, player) && player.distance == demo.distance &&
               Validator::routeCost(graph, route, cost) && cost >= player.distance.back();
    case 3:
        if (demo.cycle)
            return Validator::shortest(graph, 0, demo);
        return !demo.cycle && Validator::shortest(graph, 0, demo) && Validator::routeCost(graph, route, cost) &&
               cost >= demo.distance.back();
    case 4:
    case 5:
        return demo.connected && Validator::tree(graph, player);
    case 6:
        return Validator::schedule(graph, player);
    case 7:
        return Validator::coloring(graph, player);
    case 8:
        return Validator::critical(graph, player);
    case 9:
        return Validator::flow(graph, 0, graph.size() - 1, player);
    default:
        return false;
    }
}
int rating(bool valid, bool route, long long cost, long long optimum, int mistakes)
{
    if (!valid)
        return 0;
    if (!mistakes && (!route || cost == optimum))
        return 3;
    if (route && mistakes <= 1 && 4 * cost <= 5 * optimum)
        return 2;
    return 1;
}
int Attempt::stars() const
{
    bool travel = level == 2 || level == 3;
    return rating(valid(), travel, cost, travel ? demo.distance.back() : 0, mistakes);
}

bool Attempt::explore(int x)
{
    if (!has(available, x))
        return false;
    wrong = false;
    help = retries = 0;
    bad = -1;
    guidance.clear();
    if (phase != 2)
        available.clear();
    if (phase < 2)
    {
        Result &r = phase ? depth : breadth;
        if (phase)
        {
            if (!r.frontier.empty())
            {
                int p = r.frontier.back();
                r.parent[x] = p;
                for (auto e : graph.neighbors(p))
                    if (e.to == x)
                        r.parentEdge[x] = e.id;
            }
            r.frontier.push_back(x);
        }
        else
        {
            r.frontier.erase(find(r.frontier.begin(), r.frontier.end(), x));
            for (auto e : graph.neighbors(x))
                if (r.distance[e.to] == INF)
                {
                    r.distance[e.to] = r.distance[x] + 1;
                    r.parent[e.to] = x;
                    r.parentEdge[e.to] = e.id;
                    r.frontier.push_back(e.to);
                }
        }
        r.order.push_back(x);
        r.vertex = x;
        cursor++;
        if (phase == 0)
        {
            if (!r.frontier.empty())
                for (int v : r.frontier)
                    if (r.parent[v] == r.parent[r.frontier.front()])
                        available.push_back(v);
            feedback = "Scanned " + to_string(x) + ". New neighbours join the back of the queue.";
        }
        else
        {
            while (!r.frontier.empty())
            {
                for (auto e : graph.neighbors(r.frontier.back()))
                    if (!has(r.order, e.to))
                        available.push_back(e.to);
                if (!available.empty())
                    break;
                r.frontier.pop_back();
            }
            feedback = "Keep following the path.";
            if (!r.frontier.empty() && r.frontier.back() != x)
            {
                r.vertex = r.frontier.back();
                feedback = "Dead end at " + to_string(x) + ". Backtrack to " + to_string(r.vertex) +
                           " and try a different street.";
            }
        }
        view = r;
        if (available.empty())
        {
            phase++;
            if (phase == 1)
            {
                view = breadth;
                available = {0};
                feedback = "BFS complete. Queue empty. Start DFS at 0.";
            }
            else
            {
                for (int v = 0; v < graph.size(); v++)
                    if (!has(breadth.order, v))
                        available.push_back(v);
                player.component.assign(graph.size(), -1);
                for (int v : breadth.order)
                    player.component[v] = 0;
                player.components = 1;
                feedback = "DFS complete. Look for an unvisited group.";
                if (available.empty() && demo.cycle)
                {
                    phase = 3;
                    loop = {0};
                    for (auto e : graph.neighbors(0))
                        available.push_back(e.to);
                }
            }
        }
        return true;
    }
    if (phase == 2)
    {
        available.clear();
        for (int v = 0; v < graph.size(); v++)
        {
            if (demo.component[v] == demo.component[x])
                player.component[v] = player.components;
            if (player.component[v] < 0)
                available.push_back(v);
        }
        player.components++;
        view.component = player.component;
        cursor++;
        if (!available.empty() || done())
            return true;
        phase++;
        loop = {0};
        feedback = "Groups found. Start a loop at 0 and trace it back home.";
    }
    else
    {
        loop.push_back(x);
        if (x == 0)
        {
            player.cycle = true;
            cursor++;
            view.path = loop;
            feedback = "Closed loop! Each street was used once.";
            return true;
        }
        feedback = "Continue along another street to close the loop.";
    }
    view.path = loop;
    view.vertex = loop.back();
    for (auto e : graph.neighbors(loop.back()))
        if ((e.to == 0 && loop.size() >= 3) || (!has(loop, e.to) && graph.degree(e.to) > 1))
            available.push_back(e.to);
    return true;
}
int Attempt::suggestion() const
{
    if (done())
        return -1;
    auto &d = next();
    if (level == 9 && d.input == Input::Vertex)
        return available.front();
    if (level == 1 || d.input == Input::Edge && level == 5)
        return available.front();
    if ((level == 2 && d.input == Input::Vertex) || (level == 4 && d.input == Input::Edge))
        return available.front();
    if (d.input == Input::Start)
        return 0;
    if (d.input == Input::Schedule)
        return player.frontier.front();
    if (d.input == Input::Group)
    {
        for (auto a : graph.neighbors(d.item))
            if (player.color[a.to] != -1)
                return 1 - player.color[a.to];
        return 0;
    }
    if (level == 8)
    {
        bool vertex = d.input == Input::Vertex;
        for (int x : vertex ? demo.points : demo.bridges)
            if (!has(vertex ? player.points : player.bridges, x))
                return x;
    }
    if (d.input == Input::Route)
    {
        auto remaining = level == 2 ? dijkstra(graph, route.back(), false) : bellmanFord(graph, route.back(), false);
        return remaining.route(graph.size() - 1).at(1);
    }
    return d.expected;
}
void Attempt::hint()
{
    if (done() || help == 3)
        return;
    hints++;
    help++;
    wrong = false;
    auto &d = next();
    int x = suggestion();
    if (help == 1)
    {
        guidance = d.hint;
        return;
    }
    string why, clue;
    if (level == 0)
    {
        const char *clues[] = {"Count the lines touching each circle between 0 and 3.",
                               "Check every entry after 1 in the list.", "Look at row 0 under column 3.",
                               "Read one street per row. Ignore the two endpoints."};
        const char *reasons[] = {"Three streets meet here.", "These three districts share a street with 1.",
                                 "The cell is zero, so no street connects them.", "Each street is listed once."};
        clue = clues[cursor];
        why = reasons[cursor];
    }
    else if (level == 1)
    {
        clue = phase == 0   ? "Read the first district in the queue."
               : phase == 1 ? depth.frontier.empty()
                                  ? "Begin at the Vault."
                                  : "Look for a new street from " + to_string(depth.frontier.back()) + "."
               : phase == 2 ? "Look at the two linked circles on the right."
                            : "Follow another side of the triangle from " + to_string(loop.back()) + ".";
        why = phase == 0   ? "It is first in the queue."
              : phase == 1 ? depth.frontier.empty() ? "It is the search entrance." : "It extends the current path."
              : phase == 2 ? "It has no route to the Vault."
              : x == 0     ? "This closes the loop."
                           : "This street can lead back to 0.";
    }
    else if (d.input == Input::Route)
    {
        clue = "Compare the arrows leaving " + to_string(route.back()) + ". Work back from 4.";
        why = "It starts the cheapest remaining route to 4.";
    }
    else if (level == 2)
    {
        clue = "Look for cost " + to_string(view.distance[x]) + " outside the settled set.";
        why = "Its cost is the lowest unsettled value.";
    }
    else if (level == 3)
    {
        clue = cursor == 0   ? "Follow 1 to 2. Subtract the rebate from the cost at 1."
               : cursor == 1 ? "Compare the values before and after the second sweep."
                             : "Check if the second pass lowered any cost.";
        why = cursor == 0   ? "The rebate reduces the cost to 2."
              : cursor == 1 ? "The second pass keeps every cost."
                            : "Stable costs rule out a reachable negative cycle.";
    }
    else if (level == 4 && d.input == Input::Edge)
    {
        clue = "Compare the remaining weights.";
        why = "This street shares the lowest cost.";
    }
    else if (level == 4)
    {
        auto e = graph.edges()[d.after.edge];
        clue = "Compare the group numbers at " + to_string(e.from) + " and " + to_string(e.to) + ".";
        why = x ? "The ends have different roots." : "Both ends are already connected.";
    }
    else if (level == 5)
    {
        clue = d.input == Input::Start ? "Any district can be the first power source."
                                       : "Find a crossing street costing " + to_string(graph.edges()[x].weight) + ".";
        why =
            d.input == Input::Start ? "Any starting point works." : "This is a cheapest link to an unpowered district.";
    }
    else if (level == 6)
    {
        clue = "There are " + to_string(player.frontier.size()) + " open tasks. Look for a double ring.";
        why = "All its prerequisites are complete.";
    }
    else if (level == 7)
    {
        clue = "Check the neighbours of " + to_string(d.item) + ". Choose the opposite letter.";
        why = cursor ? "The adjacent crew has the other letter." : "Either team works for the first district.";
    }
    else if (level == 8)
    {
        clue = d.input == Input::Vertex ? "Look outside the two outer dead ends. Check the central junctions."
                                        : "Examine the branches attached to district 3.";
        why = "Removal leaves at least one group cut off.";
    }
    else
    {
        if (d.input == Input::Vertex)
        {
            clue = walk.empty() ? "Look for the leftmost district."
                                : "Check the arrows from " + to_string(walk.back()) + ". You need " +
                                      to_string(hops[walk.back()]) + " more streets.";
            why = walk.empty() ? "This is the supply depot." : "There is space and this keeps the route shortest.";
        }
        else if (walk.empty())
        {
            clue = "Check the streets leaving 0.";
            why = "No open route reaches 5.";
        }
        else if (d.input == Input::Dispatch)
        {
            clue = "Your load is ready.";
            why = "This commits the shipment.";
        }
        else
        {
            clue = "Compare the spare room on the amber link with the other streets.";
            why = "That is the smallest remaining capacity.";
        }
    }
    guidance = help == 2 ? clue : "Choose " + d.labels[x] + ". " + why;
}
