/*
 * 题目：A* 算法 — 参考答案
 *
 * 解题思路：
 *   维护 open_set（min-heap，按 f 值排序）和 closed_set（已确定最短路径的节点）。
 *   每次取出 f 最小节点扩展，直到到达 goal。
 *   使用 parent[][] 数组记录来路，最后重建路径。
 *
 * 时间复杂度：O(E logV)（最好情况启发函数引导准确），最坏 O(V logV)
 * 空间复杂度：O(V)
 *
 * 面试追问：
 * Q1：A* 什么情况下退化为 Dijkstra？
 * A1：当 h(n) = 0 时，f = g，退化为 Dijkstra。
 *
 * Q2：启发函数必须满足什么条件才保证最优解？
 * A2：可采纳性（Admissibility）：h(n) ≤ 真实最短距离。
 *     满足此条件时，A* 保证找到最优路径。
 *     若 h 高估（过于乐观），可能找到次优路径但速度更快（Weighted A*）。
 *
 * Q3：自动驾驶中 A* 的实际局限？
 * A3：
 *   1. 仅考虑几何距离，不考虑车辆运动学约束（曲率、速度）
 *   2. 静态地图，无法处理动态障碍物（需 D* Lite 或 MPPI）
 *   3. 需结合 Hybrid A*（考虑车辆朝向）才能用于实际泊车路径规划
 */

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <climits>
#include <algorithm>
using namespace std;

using Grid = vector<vector<int>>;
using Pos  = pair<int,int>;

const int dx[] = {-1,1,0,0};
const int dy[] = {0,0,-1,1};

struct Node {
    float f, g;
    int r, c;
    bool operator>(const Node& o) const { return f > o.f; }
};

float heuristic(int r1, int c1, int r2, int c2) {
    return abs(r1-r2) + abs(c1-c2);  // 曼哈顿距离
}

vector<Pos> astar(const Grid& grid, Pos start, Pos goal) {
    if (start == goal) return {start};

    int rows = grid.size(), cols = grid[0].size();
    vector<vector<float>> g(rows, vector<float>(cols, 1e9f));
    vector<vector<Pos>> parent(rows, vector<Pos>(cols, {-1,-1}));
    vector<vector<bool>> closed(rows, vector<bool>(cols, false));

    priority_queue<Node, vector<Node>, greater<Node>> open;
    g[start.first][start.second] = 0;
    open.push({heuristic(start.first,start.second,goal.first,goal.second), 0,
               start.first, start.second});

    while (!open.empty()) {
        auto [f, gc, r, c] = open.top(); open.pop();
        if (closed[r][c]) continue;
        closed[r][c] = true;

        if (r == goal.first && c == goal.second) {
            // 重建路径
            vector<Pos> path;
            for (Pos cur = goal; cur.first != -1; cur = parent[cur.first][cur.second])
                path.push_back(cur);
            reverse(path.begin(), path.end());
            return path;
        }

        for (int d = 0; d < 4; d++) {
            int nr = r+dx[d], nc = c+dy[d];
            if (nr<0||nr>=rows||nc<0||nc>=cols) continue;
            if (grid[nr][nc]==1 || closed[nr][nc]) continue;
            float ng = g[r][c] + 1.0f;
            if (ng < g[nr][nc]) {
                g[nr][nc] = ng;
                parent[nr][nc] = {r, c};
                float h = heuristic(nr, nc, goal.first, goal.second);
                open.push({ng+h, ng, nr, nc});
            }
        }
    }
    return {};  // 无路径
}

void printGrid(const Grid& grid, const vector<Pos>& path) {
    auto vis = grid;
    for (auto [r,c] : path) vis[r][c] = 2;
    for (auto& row : vis) {
        for (int v : row) cout << (v==0?'.':v==1?'#':'*') << " ";
        cout << endl;
    }
}

int main() {
    Grid g1 = {{0,0,0,0,0},{0,1,1,1,0},{0,0,0,1,0},{0,1,0,0,0},{0,0,0,0,0}};
    auto p1 = astar(g1, {0,0}, {4,4});
    cout << "Test1 路径长度: " << p1.size() << endl;
    printGrid(g1, p1);

    Grid g2 = {{0,1,0},{1,1,0},{0,1,0}};
    auto p2 = astar(g2, {0,0}, {2,0});
    cout << "\nTest2: " << (p2.empty() ? "无路径（正确）" : "找到路径（错误）") << endl;

    auto p3 = astar(g1, {2,2}, {2,2});
    cout << "\nTest3 起点==终点长度: " << p3.size() << "  (expected 1)" << endl;

    return 0;
}
