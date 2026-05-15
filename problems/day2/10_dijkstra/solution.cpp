/*
 * 题目：Dijkstra 最短路径算法 — 参考答案
 *
 * 解题思路（优先队列优化）：
 *   使用 min-heap（priority_queue + greater）存储 (距离, 节点) 对。
 *   每次取出距离最小的节点 u，尝试松弛所有出边。
 *   关键优化：用 visited[] 或比较 dist[u] 是否已更新来跳过过期节点。
 *
 * 时间复杂度：O((V+E) logV)
 * 空间复杂度：O(V+E)
 *
 * 面试追问：
 * Q1：为什么 Dijkstra 不能有负权边？
 * A1：负权边会使已处理节点的距离需要重新更新，
 *     而 Dijkstra 假设取出的节点距离已是最小值（贪心性质被破坏）。
 *     负权边应使用 Bellman-Ford（O(VE)）或 SPFA。
 *
 * Q2：A* 和 Dijkstra 的关系？
 * A2：Dijkstra = A*(h=0)。A* 用启发函数 h 引导搜索方向，
 *     在已知目标位置时大幅减少搜索节点数，适合自动驾驶路径规划。
 *
 * Q3：稠密图（E≈V²）和稀疏图（E≈V）哪种适合优先队列版本？
 * A3：稀疏图用优先队列 O((V+E)logV) 更好；
 *     稠密图用朴素 Dijkstra O(V²) 反而更优（无堆操作开销）。
 */

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

struct Edge { int to, weight; };
using pii = pair<int,int>;  // (距离, 节点)

vector<int> dijkstra(int n, vector<vector<Edge>>& graph, int src) {
    vector<int> dist(n, INT_MAX);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;  // 过期节点，跳过
        for (auto& e : graph[u]) {
            if (dist[u] + e.weight < dist[e.to]) {
                dist[e.to] = dist[u] + e.weight;
                pq.push({dist[e.to], e.to});
            }
        }
    }
    return dist;
}

vector<int> dijkstraWithPath(int n, vector<vector<Edge>>& graph,
                              int src, vector<int>& prev) {
    vector<int> dist(n, INT_MAX);
    prev.assign(n, -1);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        for (auto& e : graph[u]) {
            if (dist[u] + e.weight < dist[e.to]) {
                dist[e.to] = dist[u] + e.weight;
                prev[e.to] = u;
                pq.push({dist[e.to], e.to});
            }
        }
    }
    return dist;
}

vector<int> reconstructPath(const vector<int>& prev, int src, int dst) {
    vector<int> path;
    for (int v = dst; v != -1; v = prev[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    if (path.empty() || path[0] != src) return {};
    return path;
}

int main() {
    int n1 = 4;
    vector<vector<Edge>> g1(n1);
    g1[0].push_back({1,4}); g1[0].push_back({2,1});
    g1[2].push_back({1,2}); g1[1].push_back({3,1}); g1[2].push_back({3,5});

    auto d1 = dijkstra(n1, g1, 0);
    cout << "Test1 dist from 0: ";
    for (int i=0; i<n1; i++) cout << i << ":" << d1[i] << " ";
    cout << "\n  (expected 0:0 1:3 2:1 3:4)" << endl;

    vector<int> prev;
    dijkstraWithPath(n1, g1, 0, prev);
    auto path = reconstructPath(prev, 0, 3);
    cout << "Test2 path 0→3: ";
    for (int v : path) cout << v << " ";
    cout << "\n  (expected 0→2→1→3)" << endl;

    int n3 = 3;
    vector<vector<Edge>> g3(n3);
    g3[0].push_back({1,1});
    auto d3 = dijkstra(n3, g3, 0);
    cout << "Test3 dist 0→2: " << (d3[2]==INT_MAX ? "INF(正确)" : "错误") << endl;

    return 0;
}
