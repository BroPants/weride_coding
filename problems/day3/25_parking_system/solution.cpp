/*
 * 题目：停车场车辆调度与路径规划系统（场景设计题）
 *
 * 题目描述：
 *   设计一个自动泊车系统，支持：
 *   1. 在栅格地图上为车辆规划从入口到停车位的路径
 *   2. 处理动态障碍物（行人、其他车辆）
 *   3. 优化目标：时间最短 or 转向次数最少
 *
 * 本文件展示系统骨架代码，面试时通常口述设计 + 写关键模块
 *
 * 面试追问：
 * Q1：为什么用栅格地图而不是语义地图？
 * A1：栅格简单直接，A* 可直接在上面规划；语义地图（道路/停车位）
 *     精度更高但构建成本大，适合已知地图的结构化停车场。
 *
 * Q2：遇到动态障碍物（行人突然出现）怎么处理？
 * A2：D* Lite 算法：当地图更新时只重新规划受影响的局部路径，
 *     比完全重规划效率高。
 *     实践中也用 MPC（模型预测控制）做在线轨迹修正。
 *
 * Q3：路径最优的定义如何权衡时间和转向？
 * A3：代价函数 cost = α*时间 + β*转向次数
 *     α,β 由优先级决定；或先按时间规划，后处理减少锐角转弯（路径平滑）
 *
 * Q4：如何处理多车同时泊车（资源竞争）？
 * A4：时空规划（Space-Time A*）：在路径节点上加时间维度，
 *     两辆车的时空轨迹不允许重叠，全局调度避免碰撞。
 */

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <cmath>
using namespace std;

// 停车场地图
struct ParkingMap {
    int rows, cols;
    vector<vector<int>> grid;  // 0=通行, 1=障碍, 2=停车位
    // 动态障碍物（位置 → 预计消失时刻）
    unordered_map<int, double> dynamic_obstacles;

    ParkingMap(int r, int c) : rows(r), cols(c), grid(r, vector<int>(c, 0)) {}

    int encode(int r, int c) const { return r * cols + c; }
    bool inBounds(int r, int c) const { return r>=0&&r<rows&&c>=0&&c<cols; }
    bool passable(int r, int c, double t=0) const {
        if (!inBounds(r,c)) return false;
        if (grid[r][c] == 1) return false;
        // 动态障碍：检查该时刻是否被占用
        auto it = dynamic_obstacles.find(encode(r,c));
        if (it != dynamic_obstacles.end() && t < it->second) return false;
        return true;
    }
};

using Pos = pair<int,int>;
const int dr[] = {-1,1,0,0};
const int dc[] = {0,0,-1,1};

// A* 规划（静态地图）
struct Node {
    float f, g;
    int r, c;
    bool operator>(const Node& o) const { return f > o.f; }
};

vector<Pos> planPath(const ParkingMap& map, Pos start, Pos goal) {
    if (start == goal) return {start};
    int R = map.rows, C = map.cols;
    vector<vector<float>> g(R, vector<float>(C, 1e9f));
    vector<vector<Pos>> parent(R, vector<Pos>(C, {-1,-1}));
    vector<vector<bool>> closed(R, vector<bool>(C, false));
    priority_queue<Node, vector<Node>, greater<Node>> pq;

    g[start.first][start.second] = 0;
    float h0 = abs(start.first-goal.first) + abs(start.second-goal.second);
    pq.push({h0, 0, start.first, start.second});

    while (!pq.empty()) {
        auto [f,gc,r,c] = pq.top(); pq.pop();
        if (closed[r][c]) continue;
        closed[r][c] = true;

        if (r==goal.first && c==goal.second) {
            vector<Pos> path;
            for (Pos cur=goal; cur.first!=-1; cur=parent[cur.first][cur.second])
                path.push_back(cur);
            reverse(path.begin(), path.end());
            return path;
        }

        for (int d=0; d<4; d++) {
            int nr=r+dr[d], nc=c+dc[d];
            if (!map.passable(nr,nc)) continue;
            if (closed[nr][nc]) continue;
            float ng = g[r][c] + 1.0f;
            if (ng < g[nr][nc]) {
                g[nr][nc] = ng;
                parent[nr][nc] = {r,c};
                float h = abs(nr-goal.first)+abs(nc-goal.second);
                pq.push({ng+h, ng, nr, nc});
            }
        }
    }
    return {};
}

// 简单路径平滑（去除共线中间点）
vector<Pos> smoothPath(const vector<Pos>& path) {
    if (path.size() < 3) return path;
    vector<Pos> smooth = {path[0]};
    for (int i=1; i<(int)path.size()-1; i++) {
        int dr1 = path[i].first  - path[i-1].first;
        int dc1 = path[i].second - path[i-1].second;
        int dr2 = path[i+1].first  - path[i].first;
        int dc2 = path[i+1].second - path[i].second;
        if (dr1 != dr2 || dc1 != dc2)  // 方向改变（转弯点）保留
            smooth.push_back(path[i]);
    }
    smooth.push_back(path.back());
    return smooth;
}

int main() {
    // 构建 10×10 停车场地图
    ParkingMap pmap(10, 10);
    // 设置障碍（车位边界）
    for (int i=2; i<8; i++) pmap.grid[3][i] = 1;  // 水平墙
    pmap.grid[3][5] = 0;  // 留通道

    // 标记停车位
    for (int i=1; i<5; i++) pmap.grid[7][i] = 2;

    Pos entrance = {0, 5};
    Pos parking  = {8, 2};

    auto path = planPath(pmap, entrance, parking);
    cout << "原始路径长度: " << path.size() << " 步" << endl;
    cout << "路径: ";
    for (auto [r,c] : path) cout << "(" << r << "," << c << ")";
    cout << endl;

    auto smooth = smoothPath(path);
    cout << "平滑后转弯点数: " << smooth.size() << endl;

    // 添加动态障碍物（行人在 t=0 时在 (4,5)，t=2 离开）
    pmap.dynamic_obstacles[pmap.encode(4,5)] = 2.0;
    auto path2 = planPath(pmap, entrance, parking);
    cout << "\n绕过动态障碍路径长度: " << path2.size() << endl;

    return 0;
}
