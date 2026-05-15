/*
 * 题目：DBSCAN 聚类算法（点云处理）
 *
 * 描述：
 *   DBSCAN（Density-Based Spatial Clustering of Applications with Noise）
 *   是一种基于密度的聚类算法，适合点云中的目标分割。
 *
 * 两个关键参数：
 *   eps：邻域半径（两点距离 ≤ eps 认为是邻居）
 *   min_pts：成为核心点所需的最少邻居数（含自身）
 *
 * 三种点的类型：
 *   核心点（Core）：邻域内点数 ≥ min_pts
 *   边界点（Border）：在某核心点邻域内，但自身不是核心点
 *   噪声点（Noise）：既不是核心点也不是边界点，标记为 -1
 *
 * 算法流程：
 *   1. 对每个未访问点，计算其邻域（距离 ≤ eps 的所有点）
 *   2. 若邻域点数 ≥ min_pts，以该点为核心扩展新簇
 *   3. 扩展：将邻域内未标记的点加入簇，若为核心点则继续扩展
 *   4. 非核心点仅作为边界点加入，不扩展
 *   5. 孤立点标记为噪声（-1）
 *
 * 时间复杂度：O(n²)（朴素实现），O(n logn)（kd-tree 加速）
 *
 * 自动驾驶应用：
 *   - 激光雷达点云中分离不同目标（车、人、障碍物）
 *   - 无需预设簇数，可自动发现任意形状的簇
 *   - 自然处理噪声点（稀疏点直接过滤）
 */

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

struct Point2D { float x, y; };

// TODO: 计算两点欧式距离
float distance(const Point2D& a, const Point2D& b) {
    return 0.0f;
}

// TODO: 找点 p 的所有邻居下标（距离 ≤ eps）
vector<int> rangeQuery(const vector<Point2D>& points, int idx, float eps) {
    return {};
}

// TODO: DBSCAN 主函数
//       返回 labels[]，labels[i] = 所属簇编号（从0开始），-1 表示噪声
vector<int> dbscan(const vector<Point2D>& points, float eps, int min_pts) {
    return {};
}

int main() {
    // 测试1：两个明显的簇 + 1个噪声点
    vector<Point2D> pts1 = {
        // 簇A
        {1, 1}, {1.5f, 1}, {1, 1.5f}, {1.5f, 1.5f},
        // 簇B
        {5, 5}, {5.5f, 5}, {5, 5.5f}, {5.5f, 5.5f},
        // 噪声
        {10, 10}
    };
    auto labels1 = dbscan(pts1, 1.0f, 3);
    cout << "Test1 labels: ";
    for (int l : labels1) cout << l << " ";
    cout << endl;
    cout << "  (expected 2个簇各4点，噪声点=-1)" << endl;

    // 统计
    int clusters = 0;
    for (int l : labels1) if (l > clusters) clusters = l;
    int noise = 0;
    for (int l : labels1) if (l == -1) noise++;
    cout << "  簇数=" << clusters+1 << " 噪声点=" << noise
         << "  (expected 2 簇, 1 噪声)" << endl;

    // 测试2：所有点在一个簇
    vector<Point2D> pts2 = {{0,0},{0.3f,0},{0,0.3f},{0.3f,0.3f}};
    auto labels2 = dbscan(pts2, 0.5f, 2);
    cout << "\nTest2 labels: ";
    for (int l : labels2) cout << l << " ";
    cout << "  (expected 全为0)" << endl;

    // 测试3：所有点都是噪声（距离太远）
    vector<Point2D> pts3 = {{0,0},{5,5},{10,10}};
    auto labels3 = dbscan(pts3, 1.0f, 2);
    cout << "\nTest3 labels: ";
    for (int l : labels3) cout << l << " ";
    cout << "  (expected 全为-1)" << endl;

    return 0;
}
