// =====================================================================
//  ADS103  --  Pathfinding visualiser (BFS, DFS, Dijkstra, A*).
//
//  A grid with walls. Each algorithm searches from S to G and the path
//  is drawn with '*'. This is the flagship: it exercises graphs, queues,
//  and priority queues, and it is directly relevant to game AI.
//
//  Legend:  S start   G goal   # wall   . open   * path   , visited
//
//  Build:  g++ -std=c++17 -O2 pathfinding.cpp -o pathfinding
//  Run:    ./pathfinding
// =====================================================================
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <cmath>
#include <algorithm>
#include <string>

struct Cell { int r, c; };
bool operator==(const Cell& a, const Cell& b) { return a.r == b.r && a.c == b.c; }

// The map: S = start, G = goal, # = wall.
std::vector<std::string> MAP = {
    "S............",
    "..#####.###..",
    "..#...#......",
    "..#.#.#.####.",
    "....#...#....",
    "..###.###.##.",
    "..#.......#..",
    "..#.#####.#..",
    "....#.....#.G",
};

const int ROWS = (int)MAP.size();
const int COLS = (int)MAP[0].size();

Cell find_char(char target) {
    for (int r = 0; r < ROWS; ++r)
        for (int c = 0; c < COLS; ++c)
            if (MAP[r][c] == target) return {r, c};
    return {-1, -1};
}

bool walkable(int r, int c) {
    return r >= 0 && r < ROWS && c >= 0 && c < COLS && MAP[r][c] != '#';
}

// Reconstruct and draw the path from a parent grid.
void draw(const std::vector<std::vector<Cell>>& parent, Cell start, Cell goal,
          const std::string& name, int expanded) {
    std::vector<std::string> out = MAP;
    Cell cur = goal;
    int length = 0;
    if (!(parent[goal.r][goal.c] == Cell{-1, -1}) || goal == start) {
        while (!(cur == start)) {
            if (MAP[cur.r][cur.c] == '.') out[cur.r][cur.c] = '*';
            ++length;
            cur = parent[cur.r][cur.c];
            if (cur.r == -1) break;   // no path
        }
    }
    std::cout << "\n=== " << name << " ===\n";
    if (cur.r == -1) { std::cout << "  (no path found)\n"; return; }
    for (const auto& row : out) std::cout << "  " << row << "\n";
    std::cout << "  path length: " << length << "   nodes expanded: " << expanded << "\n";
}

const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};

// ---- Breadth-First Search: shortest path on an unweighted grid --------
void bfs(Cell start, Cell goal) {
    std::vector<std::vector<bool>> seen(ROWS, std::vector<bool>(COLS, false));
    std::vector<std::vector<Cell>> parent(ROWS, std::vector<Cell>(COLS, {-1, -1}));
    std::queue<Cell> frontier;
    frontier.push(start); seen[start.r][start.c] = true;
    int expanded = 0;
    while (!frontier.empty()) {
        Cell cur = frontier.front(); frontier.pop(); ++expanded;
        if (cur == goal) break;
        for (int i = 0; i < 4; ++i) {
            int nr = cur.r + DR[i], nc = cur.c + DC[i];
            if (walkable(nr, nc) && !seen[nr][nc]) {
                seen[nr][nc] = true; parent[nr][nc] = cur;
                frontier.push({nr, nc});
            }
        }
    }
    draw(parent, start, goal, "BFS (shortest, unweighted)", expanded);
}

// ---- Depth-First Search: finds *a* path, not the shortest -------------
void dfs(Cell start, Cell goal) {
    std::vector<std::vector<bool>> seen(ROWS, std::vector<bool>(COLS, false));
    std::vector<std::vector<Cell>> parent(ROWS, std::vector<Cell>(COLS, {-1, -1}));
    std::stack<Cell> frontier;
    frontier.push(start); seen[start.r][start.c] = true;
    int expanded = 0;
    while (!frontier.empty()) {
        Cell cur = frontier.top(); frontier.pop(); ++expanded;
        if (cur == goal) break;
        for (int i = 0; i < 4; ++i) {
            int nr = cur.r + DR[i], nc = cur.c + DC[i];
            if (walkable(nr, nc) && !seen[nr][nc]) {
                seen[nr][nc] = true; parent[nr][nc] = cur;
                frontier.push({nr, nc});
            }
        }
    }
    draw(parent, start, goal, "DFS (any path)", expanded);
}

// A node ordered by cost, for the priority-queue searches.
struct PQItem {
    Cell cell;
    int priority;
    bool operator>(const PQItem& o) const { return priority > o.priority; }
};

// ---- Dijkstra: cheapest path with (here uniform) edge costs -----------
void dijkstra(Cell start, Cell goal) {
    std::vector<std::vector<int>> dist(ROWS, std::vector<int>(COLS, 1e9));
    std::vector<std::vector<Cell>> parent(ROWS, std::vector<Cell>(COLS, {-1, -1}));
    std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> pq;
    dist[start.r][start.c] = 0;
    pq.push({start, 0});
    int expanded = 0;
    while (!pq.empty()) {
        PQItem top = pq.top(); pq.pop();
        Cell cur = top.cell;
        if (top.priority > dist[cur.r][cur.c]) continue;   // stale entry
        ++expanded;
        if (cur == goal) break;
        for (int i = 0; i < 4; ++i) {
            int nr = cur.r + DR[i], nc = cur.c + DC[i];
            if (!walkable(nr, nc)) continue;
            int nd = dist[cur.r][cur.c] + 1;                // uniform cost
            if (nd < dist[nr][nc]) {
                dist[nr][nc] = nd; parent[nr][nc] = cur;
                pq.push({{nr, nc}, nd});
            }
        }
    }
    draw(parent, start, goal, "Dijkstra (cheapest)", expanded);
}

// ---- A*: Dijkstra + Manhattan heuristic = fewer nodes expanded --------
int manhattan(Cell a, Cell b) { return std::abs(a.r - b.r) + std::abs(a.c - b.c); }

void astar(Cell start, Cell goal) {
    std::vector<std::vector<int>> g(ROWS, std::vector<int>(COLS, 1e9));
    std::vector<std::vector<Cell>> parent(ROWS, std::vector<Cell>(COLS, {-1, -1}));
    std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> pq;
    std::vector<std::vector<bool>> closed(ROWS, std::vector<bool>(COLS, false));
    g[start.r][start.c] = 0;
    pq.push({start, manhattan(start, goal)});
    int expanded = 0;
    while (!pq.empty()) {
        Cell cur = pq.top().cell; pq.pop();
        if (closed[cur.r][cur.c]) continue;   // skip stale duplicate
        closed[cur.r][cur.c] = true;
        ++expanded;
        if (cur == goal) break;
        for (int i = 0; i < 4; ++i) {
            int nr = cur.r + DR[i], nc = cur.c + DC[i];
            if (!walkable(nr, nc)) continue;
            int ng = g[cur.r][cur.c] + 1;
            if (ng < g[nr][nc]) {
                g[nr][nc] = ng; parent[nr][nc] = cur;
                pq.push({{nr, nc}, ng + manhattan({nr, nc}, goal)});
            }
        }
    }
    draw(parent, start, goal, "A* (Dijkstra + heuristic)", expanded);
}

int main() {
    Cell start = find_char('S');
    Cell goal  = find_char('G');
    std::cout << "Grid " << ROWS << "x" << COLS
              << "   S=" << start.r << "," << start.c
              << "   G=" << goal.r << "," << goal.c << "\n";
    bfs(start, goal);
    dfs(start, goal);
    dijkstra(start, goal);
    astar(start, goal);
    std::cout << "\nNote how A* usually expands the fewest nodes to reach G.\n";
    return 0;
}
