/*
 * 题目：DBSCAN 聚类算法 — 参考答案
 *
 * 解题思路（BFS 扩展）：
 *   1. 对每个未访问点计算邻居
 *   2. 若邻居数 ≥ min_pts，以该点为核心，BFS 扩展新簇
 *   3. 扩展过程中，边界点（邻居少）加入簇但不再扩展
 *   4. 未被任何核心点覆盖的点标记为噪声（-1）
 *
 * 时间复杂度：O(n²)（朴素 rangeQuery）
 *             O(n logn)（kd-tree 加速 rangeQuery）
 * 空间复杂度：O(n)
 *
 * 面试追问：
 * Q1：DBSCAN vs K-Means，各自适合什么场景？
 * A1：K-Means：需预设 K，适合凸形簇，对离群点敏感
 *     DBSCAN：无需预设 K，发现任意形状簇，自动过滤噪声
 *     点云目标分割用 DBSCAN 更合适（簇形状不规则、有大量地面噪声）
 *
 * Q2：如何调整 eps 和 min_pts？
 * A2：eps：k-距离图（排序每个点到第k近邻的距离，找"肘点"）
 *     min_pts：通常设为维度数+1，对于3D点云设为3-5
 *
 * Q3：3D 点云中 DBSCAN 的典型用法？
 * A3：
 *   1. 地面点滤除（RANSAC平面拟合）
 *   2. 剩余点做 DBSCAN（eps≈0.5m，min_pts=5）
 *   3. 每个簇对应一个潜在目标，计算包围盒
 *   4. 送入分类网络（车/人/非机动车）
 */

#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
using namespace std;

struct Point2D { float x, y; };

float distance(const Point2D& a, const Point2D& b) {
    float dx = a.x-b.x, dy = a.y-b.y;
    return sqrtf(dx*dx + dy*dy);
}

vector<int> rangeQuery(const vector<Point2D>& pts, int idx, float eps) {
    vector<int> neighbors;
    for (int i=0; i<(int)pts.size(); i++)
        if (distance(pts[idx], pts[i]) <= eps)
            neighbors.push_back(i);
    return neighbors;
}

vector<int> dbscan(const vector<Point2D>& pts, float eps, int min_pts) {
    int n = pts.size();
    vector<int> labels(n, -2);  // -2=未访问, -1=噪声, >=0=簇编号
    int cluster_id = 0;

    for (int i = 0; i < n; i++) {
        if (labels[i] != -2) continue;  // 已访问
        auto neighbors = rangeQuery(pts, i, eps);

        if ((int)neighbors.size() < min_pts) {
            labels[i] = -1;  // 暂标为噪声（可能后来变边界点）
            continue;
        }

        // 核心点，扩展新簇
        labels[i] = cluster_id;
        queue<int> Q;
        for (int nb : neighbors) Q.push(nb);

        while (!Q.empty()) {
            int j = Q.front(); Q.pop();
            if (labels[j] == -1) labels[j] = cluster_id;  // 噪声→边界
            if (labels[j] != -2) continue;                 // 已处理

            labels[j] = cluster_id;
            auto nb2 = rangeQuery(pts, j, eps);
            if ((int)nb2.size() >= min_pts)
                for (int k : nb2) Q.push(k);
        }
        cluster_id++;
    }
    return labels;
}

int main() {
    vector<Point2D> p1 = {
        {1,1},{1.5f,1},{1,1.5f},{1.5f,1.5f},
        {5,5},{5.5f,5},{5,5.5f},{5.5f,5.5f},
        {10,10}
    };
    auto l1 = dbscan(p1, 1.0f, 3);
    cout << "Test1 labels: ";
    for (int l:l1) cout<<l<<" ";
    int cls=0; for(int l:l1) cls=max(cls,l);
    int noise=0; for(int l:l1) if(l==-1) noise++;
    cout << "\n  簇数=" << cls+1 << " 噪声=" << noise << "  (expected 2 1)" << endl;

    vector<Point2D> p2={{0,0},{0.3f,0},{0,0.3f},{0.3f,0.3f}};
    auto l2 = dbscan(p2, 0.5f, 2);
    cout << "\nTest2: "; for(int l:l2) cout<<l<<" "; cout << "  (expected 全0)" << endl;

    vector<Point2D> p3={{0,0},{5,5},{10,10}};
    auto l3 = dbscan(p3, 1.0f, 2);
    cout << "\nTest3: "; for(int l:l3) cout<<l<<" "; cout << "  (expected 全-1)" << endl;

    return 0;
}
