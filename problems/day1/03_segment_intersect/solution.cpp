/*
 * 题目：线段相交判断 + 交点坐标 — 参考答案
 *
 * 解题思路（参数方程法）：
 *   设 P(t) = A + t*(B-A)，t ∈ [0,1]
 *       Q(s) = C + s*(D-C)，s ∈ [0,1]
 *   令 P = Q，展开得到：
 *     A.x + t*(B.x-A.x) = C.x + s*(D.x-C.x)
 *     A.y + t*(B.y-A.y) = C.y + s*(D.y-C.y)
 *   解出：
 *     t = cross(C-A, D-C) / cross(B-A, D-C)
 *     s = cross(C-A, B-A) / cross(B-A, D-C)
 *   其中 cross(u,v) = u.x*v.y - u.y*v.x（2D 叉积）
 *   分母 denom = cross(B-A, D-C)
 *     denom ≈ 0 → 平行（或共线）
 *     t,s ∈ [0,1] → 相交
 *
 * 时间复杂度：O(1)
 * 空间复杂度：O(1)
 *
 * 面试追问：
 * Q1：共线重叠怎么处理？
 * A1：denom=0 时判断点是否在对方线段上（用点积检查范围），
 *     若是则重叠，可返回重叠段端点。
 *
 * Q2：为什么用 EPSILON 而不是直接比较 0？
 * A2：浮点数计算存在精度误差，直接==0可能漏判，
 *     通常取 EPSILON=1e-9。
 *
 * Q3：自动驾驶中线段相交的应用场景？
 * A3：判断车道线是否与路径相交、碰撞检测（障碍物边界与车辆轮廓）、
 *     感知中判断目标是否穿越虚拟线（电子围栏）。
 */

#include <iostream>
#include <cmath>
using namespace std;

const float EPSILON = 1e-9f;

struct Point { float x, y; };

float cross(Point u, Point v) {
    return u.x * v.y - u.y * v.x;
}

Point sub(Point a, Point b) { return {a.x-b.x, a.y-b.y}; }
Point add(Point a, Point b) { return {a.x+b.x, a.y+b.y}; }
Point scale(Point a, float t) { return {a.x*t, a.y*t}; }

bool segmentIntersect(Point A, Point B, Point C, Point D, Point& result) {
    Point r = sub(B, A);
    Point s = sub(D, C);
    float denom = cross(r, s);

    Point CA = sub(C, A);
    float t = cross(CA, s) / denom;
    float u = cross(CA, r) / denom;

    if (fabsf(denom) < EPSILON) {
        // 平行或共线（本题不处理重叠，直接返回 false）
        return false;
    }

    if (t >= -EPSILON && t <= 1.0f + EPSILON &&
        u >= -EPSILON && u <= 1.0f + EPSILON) {
        // 交点 = A + t*(B-A)
        result = add(A, scale(r, t));
        return true;
    }
    return false;
}

int main() {
    Point result;

    Point A1={0,0}, B1={4,4}, C1={0,4}, D1={4,0};
    if (segmentIntersect(A1,B1,C1,D1,result))
        cout << "Test1: ("<<result.x<<","<<result.y<<")  (expected (2,2))" << endl;

    Point A2={0,0}, B2={4,0}, C2={0,2}, D2={4,2};
    cout << "Test2: " << (segmentIntersect(A2,B2,C2,D2,result) ? "相交（错误）" : "平行不相交（正确）") << endl;

    Point A3={0,1}, B3={4,1}, C3={2,0}, D3={2,2};
    if (segmentIntersect(A3,B3,C3,D3,result))
        cout << "Test3: ("<<result.x<<","<<result.y<<")  (expected (2,1))" << endl;

    Point A4={0,0}, B4={1,1}, C4={2,0}, D4={3,1};
    cout << "Test4: " << (segmentIntersect(A4,B4,C4,D4,result) ? "相交（错误）" : "不相交（正确）") << endl;

    Point A5={0,0}, B5={2,2}, C5={2,2}, D5={4,0};
    if (segmentIntersect(A5,B5,C5,D5,result))
        cout << "Test5: ("<<result.x<<","<<result.y<<")  (expected (2,2))" << endl;

    return 0;
}
