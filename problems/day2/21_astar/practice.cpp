/*
 * 题目：A* 算法（栅格地图路径规划，自动驾驶场景）
 *
 * 描述：
 *   给定一个二维栅格地图，0 表示可通行，1 表示障碍物。
 *   从起点 start 到终点 goal，使用 A* 算法找到最短路径。
 *
 * A* 核心思想：
 *   f(n) = g(n) + h(n)
 *     g(n) = 从起点到节点 n 的实际代价
 *     h(n) = 从 n 到终点的启发式估计（不高估，才能保证最优）
 *   启发函数选择：
 *     - 曼哈顿距离（仅四向移动时最优）：|dx| + |dy|
 *     - 欧式距离（八向移动时常用）：sqrt(dx²+dy²)
 *     - 切比雪夫距离（八向等代价）：max(|dx|,|dy|)
 *
 * 与 Dijkstra 的关系：
 *   Dijkstra = A* with h(n) = 0（无启发，盲目搜索）
 *   A* 利用目标方向引导搜索，在大地图上比 Dijkstra 快得多
 *
 * 自动驾驶应用：
 *   - 停车场局部路径规划
 *   - 高精地图中的全局路由
 *   - 结合碰撞检测的机器人导航
 */

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <climits>
using namespace std;

using Grid = vector<vector<int>>;
using Pos  = pair<int,int>;

struct Node {
    int r, c;
    float f, g, h;
    bool operator>(const Node& o) const { return f > o.f; }
};

// TODO: 曼哈顿距离启发函数
float heuristic(int r1, int c1, int r2, int c2) {
    return 0.0f;
}

// TODO: A* 路径规划，返回路径坐标列表（含起终点）
//       无法到达时返回空 vector
vector<Pos> astar(const Grid& grid, Pos start, Pos goal) {
    return {};
}

void printGrid(const Grid& grid, const vector<Pos>& path) {
    Grid vis = grid;
    for (auto [r,c] : path) if (!(r==0&&c==0) && !(r==(int)grid.size()-1)) vis[r][c] = 2;
    for (auto& row : vis) {
        for (int v : row)
            cout << (v==0 ? '.' : v==1 ? '#' : '*') << " ";
        cout << endl;
    }
}

int main() {
    // 测试1：简单地图
    Grid g1 = {
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };
    auto path1 = astar(g1, {0,0}, {4,4});
    cout << "Test1 路径长度: " << path1.size() << "  (expected ≥ 9)" << endl;
    printGrid(g1, path1);

    // 测试2：无路可走
    Grid g2 = {
        {0, 1, 0},
        {1, 1, 0},
        {0, 1, 0}
    };
    auto path2 = astar(g2, {0,0}, {2,0});
    cout << "\nTest2 (expected 空): " << (path2.empty() ? "正确，无路径" : "错误") << endl;

    // 测试3：起点即终点
    auto path3 = astar(g1, {2,2}, {2,2});
    cout << "\nTest3 起点==终点: " << path3.size() << "  (expected 1)" << endl;

    return 0;
}
