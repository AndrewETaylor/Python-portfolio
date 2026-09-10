// =====================================================================
//  ADS103  --  Maze generator + solver.
//
//  Generates a perfect maze with recursive backtracking (a DFS over a
//  grid of cells, carving walls), then solves it with BFS and A*. Ties
//  together the graph algorithms from the pathfinding project.
//
//  Build:  g++ -std=c++17 -O2 maze.cpp -o maze
//  Run:    ./maze [width] [height] [seed]      e.g. ./maze 15 10 7
// =====================================================================
#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <random>
#include <algorithm>
#include <cmath>
#include <string>

struct Cell { int r, c; };
bool operator==(const Cell& a, const Cell& b) { return a.r == b.r && a.c == b.c; }

class Maze {
    int w_, h_;                       // cell dimensions
    int gw_, gh_;                     // grid dimensions (walls between cells)
    std::vector<std::string> grid_;   // '#' wall, ' ' open
    std::mt19937 rng_;

public:
    Maze(int w, int h, unsigned seed) : w_(w), h_(h), rng_(seed) {
        gw_ = w_ * 2 + 1;
        gh_ = h_ * 2 + 1;
        grid_.assign(gh_, std::string(gw_, '#'));
        generate();
    }

    // Recursive backtracker: carve passages between cells.
    void generate() {
        std::vector<std::vector<bool>> visited(h_, std::vector<bool>(w_, false));
        std::stack<Cell> path;
        Cell start{0, 0};
        visited[0][0] = true;
        grid_[1][1] = ' ';
        path.push(start);

        const int dr[4] = {-1, 1, 0, 0};
        const int dc[4] = {0, 0, -1, 1};

        while (!path.empty()) {
            Cell cur = path.top();
            std::vector<int> dirs = {0, 1, 2, 3};
            std::shuffle(dirs.begin(), dirs.end(), rng_);
            bool moved = false;
            for (int d : dirs) {
                int nr = cur.r + dr[d], nc = cur.c + dc[d];
                if (nr < 0 || nr >= h_ || nc < 0 || nc >= w_ || visited[nr][nc]) continue;
                // carve the wall between cur and neighbour, plus the neighbour cell
                grid_[cur.r * 2 + 1 + dr[d]][cur.c * 2 + 1 + dc[d]] = ' ';
                grid_[nr * 2 + 1][nc * 2 + 1] = ' ';
                visited[nr][nc] = true;
                path.push({nr, nc});
                moved = true;
                break;
            }
            if (!moved) path.pop();     // dead end -- backtrack
        }
        grid_[1][0] = 'S';                          // entrance
        grid_[gh_ - 2][gw_ - 1] = 'G';              // exit
    }

    Cell start() const { return {1, 0}; }
    Cell goal()  const { return {gh_ - 2, gw_ - 1}; }
    int rows() const { return gh_; }
    int cols() const { return gw_; }
    bool open(int r, int c) const {
        return r >= 0 && r < gh_ && c >= 0 && c < gw_ && grid_[r][c] != '#';
    }

    void print(const std::vector<Cell>& path = {}) const {
        auto marked = grid_;
        for (const Cell& cell : path)
            if (marked[cell.r][cell.c] == ' ') marked[cell.r][cell.c] = '.';
        for (const auto& row : marked) std::cout << "  " << row << "\n";
    }
};

const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};

// Reconstruct the path from a parent map.
std::vector<Cell> rebuild(const std::vector<std::vector<Cell>>& parent, Cell start, Cell goal) {
    std::vector<Cell> path;
    Cell cur = goal;
    if (parent[goal.r][goal.c] == Cell{-1, -1} && !(goal == start)) return path;
    while (!(cur == start)) { path.push_back(cur); cur = parent[cur.r][cur.c]; if (cur.r == -1) return {}; }
    path.push_back(start);
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<Cell> solve_bfs(const Maze& m, int& expanded) {
    std::vector<std::vector<bool>> seen(m.rows(), std::vector<bool>(m.cols(), false));
    std::vector<std::vector<Cell>> parent(m.rows(), std::vector<Cell>(m.cols(), {-1, -1}));
    std::queue<Cell> frontier;
    Cell start = m.start(), goal = m.goal();
    frontier.push(start); seen[start.r][start.c] = true;
    expanded = 0;
    while (!frontier.empty()) {
        Cell cur = frontier.front(); frontier.pop(); ++expanded;
        if (cur == goal) break;
        for (int i = 0; i < 4; ++i) {
            int nr = cur.r + DR[i], nc = cur.c + DC[i];
            if (m.open(nr, nc) && !seen[nr][nc]) {
                seen[nr][nc] = true; parent[nr][nc] = cur; frontier.push({nr, nc});
            }
        }
    }
    return rebuild(parent, start, goal);
}

struct PQItem { Cell cell; int priority; bool operator>(const PQItem& o) const { return priority > o.priority; } };
int manhattan(Cell a, Cell b) { return std::abs(a.r - b.r) + std::abs(a.c - b.c); }

std::vector<Cell> solve_astar(const Maze& m, int& expanded) {
    std::vector<std::vector<int>> g(m.rows(), std::vector<int>(m.cols(), 1e9));
    std::vector<std::vector<bool>> closed(m.rows(), std::vector<bool>(m.cols(), false));
    std::vector<std::vector<Cell>> parent(m.rows(), std::vector<Cell>(m.cols(), {-1, -1}));
    std::priority_queue<PQItem, std::vector<PQItem>, std::greater<PQItem>> pq;
    Cell start = m.start(), goal = m.goal();
    g[start.r][start.c] = 0;
    pq.push({start, manhattan(start, goal)});
    expanded = 0;
    while (!pq.empty()) {
        Cell cur = pq.top().cell; pq.pop();
        if (closed[cur.r][cur.c]) continue;
        closed[cur.r][cur.c] = true; ++expanded;
        if (cur == goal) break;
        for (int i = 0; i < 4; ++i) {
            int nr = cur.r + DR[i], nc = cur.c + DC[i];
            if (!m.open(nr, nc)) continue;
            int ng = g[cur.r][cur.c] + 1;
            if (ng < g[nr][nc]) {
                g[nr][nc] = ng; parent[nr][nc] = cur;
                pq.push({{nr, nc}, ng + manhattan({nr, nc}, goal)});
            }
        }
    }
    return rebuild(parent, start, goal);
}

int main(int argc, char** argv) {
    int w = (argc > 1) ? std::stoi(argv[1]) : 15;
    int h = (argc > 2) ? std::stoi(argv[2]) : 10;
    unsigned seed = (argc > 3) ? std::stoul(argv[3]) : std::random_device{}();

    Maze maze(w, h, seed);
    std::cout << "Generated " << w << "x" << h << " maze (seed " << seed << "):\n\n";
    maze.print();

    int bfs_expanded = 0, astar_expanded = 0;
    auto bfs_path   = solve_bfs(maze, bfs_expanded);
    auto astar_path = solve_astar(maze, astar_expanded);

    std::cout << "\nBFS solution (length " << bfs_path.size()
              << ", expanded " << bfs_expanded << "):\n\n";
    maze.print(bfs_path);

    std::cout << "\nA* solution (length " << astar_path.size()
              << ", expanded " << astar_expanded << "):\n\n";
    maze.print(astar_path);

    std::cout << "\nBoth find the unique shortest path; A* usually expands fewer cells.\n";
    return 0;
}
