# Vault Heist 2 | Backend
Open the parent solution with Visual Studio and Desktop development with C++. Select Release x64 and press Ctrl+F5. The console runs all checks and benchmarks automatically. Alternatively open an x64 Native Tools command prompt in this project folder and run run-tests.cmd. No Raylib or external libraries are needed. Run from this directory so the two report folders exist.

## Connecting the game
Compile backend/*.cpp in the game. Exclude tests and benchmarks from the game target because tests/AlgorithmTests.cpp owns the console main. Keep a separate test target. Person B owns level loading, controls, visuals and scoring.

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
