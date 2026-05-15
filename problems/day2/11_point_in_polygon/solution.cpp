/*
 * 题目：点是否在凸多边形/三角形内 — 参考答案
 *
 * 叉积法核心：
 *   对逆时针排列的凸多边形，点在内部当且仅当它在所有边的左侧
 *   （叉积 ≥ 0）。
 *   cross(edge, AP) = (B-A)×(P-A) > 0 表示 P 在 AB 左侧
 *
 * 时间复杂度：O(n)，n 为多边形顶点数
 * 空间复杂度：O(1)
 *
 * 面试追问：
 * Q1：如果多边形顶点顺序未知（顺时针或逆时针），怎么统一处理？
 * A1：先判断多边形方向（计算有符号面积的正负），
 *     若为顺时针则反转顶点顺序或改判断条件（全 ≤ 0）。
 *
 * Q2：对非凸多边形（凹多边形）叉积法是否有效？
 * A2：无效。凹多边形需用射线法（Ray Casting）：
 *     从点 P 向任意方向发射射线，统计与多边形边的交点数，
 *     奇数个交点 → 在内部，偶数个 → 在外部。
 *
 * Q3：自动驾驶中的应用？
 * A3：判断行人/车辆是否进入感兴趣区域（ROI）、
 *     判断目标是否在车道内（车道多边形）、
 *     判断规划路径是否与障碍物多边形相交。
 */

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

struct Point { float x, y; };

float cross(Point o, Point a, Point b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

bool pointInTriangle(Point P, Point A, Point B, Point C) {
    float d1 = cross(A, B, P);
    float d2 = cross(B, C, P);
    float d3 = cross(C, A, P);
    bool has_neg = (d1 < 0) || (d2 < 0) || (d3 < 0);
    bool has_pos = (d1 > 0) || (d2 > 0) || (d3 > 0);
    return !(has_neg && has_pos);  // 全同号
}

bool pointInConvexPolygon(Point P, const vector<Point>& polygon) {
    int n = polygon.size();
    for (int i = 0; i < n; i++) {
        Point A = polygon[i];
        Point B = polygon[(i + 1) % n];
        if (cross(A, B, P) < 0) return false;  // P 在某条边右侧 → 外部
    }
    return true;
}

int main() {
    Point A={0,0}, B={4,0}, C={2,4};
    cout << "Test1: " << pointInTriangle({2,1},A,B,C) << "  (expected 1)" << endl;
    cout << "Test2: " << pointInTriangle({5,5},A,B,C) << "  (expected 0)" << endl;
    cout << "Test3: " << pointInTriangle({2,0},A,B,C) << "  (expected 1)" << endl;
    cout << "Test4: " << pointInTriangle({0,0},A,B,C) << "  (expected 1)" << endl;

    vector<Point> square = {{0,0},{4,0},{4,4},{0,4}};
    cout << "\nTest5: " << pointInConvexPolygon({2,2},square) << "  (expected 1)" << endl;
    cout << "Test6: " << pointInConvexPolygon({5,2},square) << "  (expected 0)" << endl;
    cout << "Test7: " << pointInConvexPolygon({4,2},square) << "  (expected 1)" << endl;

    return 0;
}
