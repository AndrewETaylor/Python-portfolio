# ADS103 — Algorithms and Data Structures (C++)

Five programs. Data structures are implemented **from scratch** (no STL
containers for the structures themselves) so the mechanics are visible.

| File | What it demonstrates |
|------|----------------------|
| `data_structures.cpp` | DynamicArray, doubly-linked list, stack, queue, hash table (chaining), BST, min-heap — each templated, each self-tested. |
| `pathfinding.cpp` | **Flagship.** BFS, DFS, Dijkstra, A* on an ASCII grid with node-expansion counts. Directly relevant to game AI. |
| `sorting_benchmark.cpp` | Bubble/insertion/selection/merge/quick/heap sort + timing that shows O(n²) vs O(n log n) empirically. |
| `maze.cpp` | Recursive-backtracker maze generation, then BFS + A* solving. Ties the graph work together. |
| `scheduler.cpp` | A min-heap priority queue driving a roguelike energy-based turn system. |

## Building & running

Each file is standalone:

```bash
g++ -std=c++17 -O2 -Wall data_structures.cpp   -o data_structures   && ./data_structures
g++ -std=c++17 -O2 -Wall pathfinding.cpp        -o pathfinding       && ./pathfinding
g++ -std=c++17 -O2 -Wall sorting_benchmark.cpp  -o sorting_benchmark && ./sorting_benchmark
g++ -std=c++17 -O2 -Wall maze.cpp               -o maze              && ./maze 15 10 7
g++ -std=c++17 -O2 -Wall scheduler.cpp          -o scheduler         && ./scheduler
```

`maze` takes optional args: `./maze [width] [height] [seed]`.

All five compile warning-clean under `-Wall` and were tested with g++ 13.
