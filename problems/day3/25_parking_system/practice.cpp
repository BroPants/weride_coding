/*
 * 题目：停车场车辆调度与路径规划系统（场景设计题）
 *
 * 设计要求：
 *   给定 m×n 的停车场栅格地图（0=通行, 1=障碍, 2=停车位），
 *   实现：
 *   1. planPath(map, start, goal)：A* 规划最短路径
 *   2. smoothPath(path)：平滑路径，去掉直线段中间点（减少转弯）
 *   3. 支持动态障碍物（标记某格在时刻 t 前不可通行）
 *
 * 面试重点（口述）：
 *   - 地图表示：栅格地图（占据栅格），分辨率选择
 *   - 全局规划：A*，启发函数选曼哈顿距离
 *   - 局部重规划：D* Lite（地图更新时局部修复路径）
 *   - 路径平滑：删除共线中间点 / 贝塞尔曲线平滑
 *   - 动态障碍：时空 A*（加时间维度），或 MPC 在线修正
 *   - 多车协调：时空图中禁止两车同时占同一格
 */

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

using Pos = pair<int,int>;

struct ParkingMap {
    int rows, cols;
    vector<vector<int>> grid;

    ParkingMap(int r, int c) : rows(r), cols(c), grid(r, vector<int>(c, 0)) {}
    bool inBounds(int r, int c) const { return r>=0&&r<rows&&c>=0&&c<cols; }
    bool passable(int r, int c) const { return inBounds(r,c) && grid[r][c] != 1; }
};

// TODO: A* 路径规划
vector<Pos> planPath(const ParkingMap& map, Pos start, Pos goal) {
    return {};
}

// TODO: 路径平滑（去除直线中间点，减少 waypoint 数量）
vector<Pos> smoothPath(const vector<Pos>& path) {
    return path;
}

int main() {
    ParkingMap pmap(10, 10);
    for (int i=2; i<8; i++) pmap.grid[3][i] = 1;
    pmap.grid[3][5] = 0;  // 通道

    Pos entrance = {0, 5};
    Pos parking  = {8, 2};

    auto path = planPath(pmap, entrance, parking);
    cout << "路径长度: " << path.size() << "  (expected > 0)" << endl;
    cout << "路径: ";
    for (auto [r,c] : path) cout << "(" << r << "," << c << ")";
    cout << endl;

    auto smooth = smoothPath(path);
    cout << "平滑后节点数: " << smooth.size()
         << "  (expected ≤ " << path.size() << ")" << endl;

    return 0;
}
