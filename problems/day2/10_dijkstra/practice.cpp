/*
 * 题目：Dijkstra 最短路径算法
 *
 * 描述：
 *   给定一个带权有向图（或无向图），以及起点 src，
 *   求从 src 到所有其他节点的最短距离。
 *   边权均为非负整数。
 *
 * 输入：
 *   n     : 节点数（节点编号 0 到 n-1）
 *   edges : 边列表，每条边 {u, v, w} 表示 u→v 权重 w
 *   src   : 起始节点
 *
 * 输出：dist[] 数组，dist[i] = src 到 i 的最短距离，不可达为 INT_MAX
 *
 * 算法（优先队列优化）：
 *   1. dist[src]=0，其余 INF；min-heap 按距离排序
 *   2. 每次取出距离最小节点 u，松弛其所有出边
 *   3. 若松弛成功，将 (new_dist, v) 入堆
 *   4. 从堆中取出时，如果 dist[u] < 记录的距离，跳过（已过期节点）
 *
 * 时间复杂度：O((V+E) log V)（优先队列版本）
 */

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

struct Edge { int to, weight; };

// TODO: Dijkstra 算法
vector<int> dijkstra(int n, vector<vector<Edge>>& graph, int src) {
    vector<int> dist(n, INT_MAX);
    // 你的代码
    return dist;
}

// TODO: 扩展 - 同时记录最短路径（prev[] 数组）
vector<int> dijkstraWithPath(int n, vector<vector<Edge>>& graph, int src,
                              vector<int>& prev) {
    vector<int> dist(n, INT_MAX);
    prev.assign(n, -1);
    // 你的代码
    return dist;
}

// 辅助：从 prev[] 重建路径
vector<int> reconstructPath(const vector<int>& prev, int src, int dst) {
    vector<int> path;
    for (int v = dst; v != -1; v = prev[v])
        path.push_back(v);
    reverse(path.begin(), path.end());
    if (path[0] != src) return {};  // 不可达
    return path;
}

int main() {
    // 测试1：基本有向图
    //  0→1(4), 0→2(1), 2→1(2), 1→3(1), 2→3(5)
    int n1 = 4;
    vector<vector<Edge>> g1(n1);
    g1[0].push_back({1, 4}); g1[0].push_back({2, 1});
    g1[2].push_back({1, 2}); g1[1].push_back({3, 1}); g1[2].push_back({3, 5});

    auto d1 = dijkstra(n1, g1, 0);
    cout << "Test1 dist from 0:" << endl;
    for (int i=0; i<n1; i++)
        cout << "  to " << i << ": " << d1[i] << endl;
    cout << "  (expected: 0=0, 1=3, 2=1, 3=4)" << endl;

    // 测试2：带路径重建
    vector<int> prev;
    auto d2 = dijkstraWithPath(n1, g1, 0, prev);
    auto path = reconstructPath(prev, 0, 3);
    cout << "\nTest2 path 0→3: ";
    for (int v : path) cout << v << " ";
    cout << endl;
    cout << "  (expected: 0→2→1→3)" << endl;

    // 测试3：不可达节点
    int n3 = 3;
    vector<vector<Edge>> g3(n3);
    g3[0].push_back({1, 1});  // 节点2与其他不连通
    auto d3 = dijkstra(n3, g3, 0);
    cout << "\nTest3 dist 0→2: " << d3[2]
         << "  (expected INT_MAX=" << INT_MAX << ")" << endl;

    return 0;
}
