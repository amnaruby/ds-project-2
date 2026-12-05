# Vault Heist 2 | The Escape Network

Open the parent solution in Visual Studio with Desktop development with C++ and the v145 toolset. Choose Debug x64 and Ctrl+F5. The project uses the existing Raylib 6.2 MSVC include and lib paths under Downloads. Adjust both directories on another computer. The normal build launches the game.

## Playing

Press Continue or pick an unlocked card. A short briefing introduces the situation, your move and the rule. Click Start mission to play. Completed missions skip this screen on replay. Briefing reopens it without resetting your choices. Read the objective above the map and the current action below it. Click numbered circles for districts and street labels for roads. A street marked E2 / 5 is street 2 with cost 5. Supply maps instead show units used / capacity. A double outline marks an open move. Amber highlights the current focus. Dashed lines show a conflict or simulated outage.

Use Hint for the rule, a clue and a highlighted move. Hints are tracked independently and never lower stars. Practice and Step inspect the complete backend trace. Resume returns to your attempt. Details toggles the extra tables. Restart clears only the attempt. Check appears at completion. Escape returns to the campaign.

1.1 reads one map record at a time. 1.2 lets you choose among siblings in the BFS queue, follow any unseen DFS neighbour, find the other group and close a loop. Backtracking is automatic. 2.1 batches outgoing relaxations after each settlement. 2.2 pauses on the rebate, the next sweep and the cycle check. Both end with your own route to 4.
3.1 presents streets by increasing cost then ID until the tree is complete. 3.2 permits any start and any cheapest crossing edge. 4.1 accepts any ready task. 4.2 accepts either crew orientation. 5.1 tests removals independently against the original map. 5.2 lets you build any shortest open route. Select 0, tap the next district at each step until 5, then choose the minimum spare capacity along the route. Undo stop changes an unsent route. Only Send commits flow. Repeat until the airfield is unreachable, then Check verifies the flow and cut.

The results compare your own choices with a valid example. Route results show travel cost and heat separately. On the map, short pulses and moving lines show the most recent change without delaying the next move.

## Scoring and saves

Only committed travel raises heat. Dijkstra uses the actual street cost and a limit of ceil(1.5 times optimum) + 2, currently 13. Toll Trap keeps the agreed two heat per street and limit of 11. Reaching the limit fails the route. Other missions have no heat limit. Errors allow retries. A valid optimal run without errors earns three stars. Only routes within 125% of optimum with at most one error can earn two. All other valid completions earn one. Failed or incomplete attempts earn zero. Old best scores are preserved.

The save is %LOCALAPPDATA%\VaultHeist2\campaign.txt. VH2 precedes ten integer best scores, with zero meaning incomplete. Only a continuous completed prefix unlocks the following mission. Missing or invalid files start fresh. Wins replace the file through a temporary sibling. A write failure shows a warning and retains session progress.

## Testing
From an x64 Native Tools prompt in this folder run run-tests.cmd for pure C++ checks and timings. Run run-gui-tests.cmd for the hidden Raylib smoke test. Its first process tests navigation, retries and Mission 1. The second loads the isolated save and finishes the campaign. It injects button coordinates, not operating-system mouse events. It uses the optional NoPdbServer flag for the test binary. Production Debug retains symbols. The application entry point is GUI/main.cpp. gameplay/Attempt handles decisions and rating, gameplay/Campaign handles storage and backend contains the independent algorithms and validators.

## Backend example

    Graph g = referenceGraph(3);
    Result result = GraphAlgorithms::dijkstra(g, 0);
    IDs route = result.route(4);
    bool correct = Validator::shortest(g, 0, result);

Include backend/ReferenceGraphs.h, backend/GraphAlgorithms.h and backend/Validator.h. Mission numbers 1 through 10 follow campaign order. The PDF leaves graphs open, so these examples define the shared contract. Preserve insertion order, weights and zero-based IDs when exporting. Coordinates use a 650 by 400 canvas. Graph::neighbors returns outgoing arcs, edges stores each street once and matrix counts arcs, including parallel edges. An undirected loop contributes two to degree. The list and edge storage take O(V+E), the optional matrix O(V²) space.

Run plays result.states, Step advances one snapshot, Restart resets the index and player selections. Compare choices against the next event or validate a complete alternative. Each state describes the event just completed. Use vertex and edge for highlights, -1 for none. Frontier is FIFO front first or DFS stack top last. Distance uses INF for unreachable. ParentEdge distinguishes parallel streets. For BFS use route for hop count. For Bellman-Ford cycle means a reachable negative cycle and distances must be ignored. Never change weights for heat. Kahn cycle means impossible. Bipartite edge >= 0 identifies a conflict. Kruskal returns a forest on disconnection and Prim returns the start component. Check connected before scoring. Flow is indexed by edge ID, selected holds cut edges, sourceSide holds cut vertices on the source side. Reject invalid graph types and IDs before calling or catch standard exceptions.

## Reference outcomes
1. Map the City — degree(1)=3, neighbors 0 2 3, matrix[0][3]=0, 5 edges
2. Scout the Districts — BFS 0 1 2 3, DFS 0 1 3 2, groups 0123 / 45, cycle 0120
3. Fastest Escape — distances 0 3 1 4 7, path 0 2 1 3 4
4. Toll Trap — distances 0 4 1 4 6, path 0 1 2 3 4, no negative cycle
5. Build the Tunnel — edge IDs 0 2 3 5, weight 13
6. Power the District — edge IDs 1 2 3 6, weight 8
7. Schedule the Heist — one order 0 1 2 3 4
8. Crew Assignment — groups 0 3 5 / 1 2 4
9. Find the Weak Point — points 1 3, bridge IDs 3 4 5
10. Escape Capacity — flow 5, cut IDs 0 1, source side 0

## Verification and cost
tests/TestReport.txt records inputs, expectations and pass/fail. tests/Executions.txt gives full graph inputs, steps and actual outputs. Validator checks reachability and parent edges, path sums and relaxation inequalities, tree cuts, precedence, coloring, removal counts and flow feasibility with an equal cut. Negative cycles use an independent all-pairs check. These checks target small graphs.

For simple adjacency-list graphs with trace disabled, BFS, DFS, components, Kahn, two-color BFS and low-link DFS take O(V+E). Binary heaps give Dijkstra O((V+E) log V) and connected Prim O(E log V). Bellman-Ford takes O(VE) with early exit. Kruskal sorts in O(E log E) and uses path compression and union by size. Edmonds-Karp takes O(VE²) with BFS residual paths. Allow O(V) initialization. Recursive DFS needs stack space proportional to depth. Snapshots add copying and storage proportional to all recorded arrays. Disable them with the last argument false for timing.

benchmarks/Results.txt contains measured means for 50 runs per size. Construction, validation and snapshots are excluded. The sparse graphs favor early termination in Bellman-Ford and an immediate triangle conflict in coloring. Timings illustrate these inputs only and vary by machine.



