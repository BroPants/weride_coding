/*
 * 题目：点是否在凸多边形/三角形内（文远知行感知面试真题）
 *
 * 子题1：点 P 是否在三角形 ABC 内
 * 子题2：点 P 是否在凸多边形内（顶点按逆时针排列）
 *
 * 方法：叉积法（适用于凸多边形）
 *   对于凸多边形的每条有向边 V_i → V_{i+1}：
 *     计算 cross(V_{i+1} - V_i, P - V_i)
 *   若所有叉积同号（全 ≥ 0 或全 ≤ 0），则 P 在多边形内（含边界）
 *
 *   叉积 cross(a, b) = a.x*b.y - a.y*b.x
 *   > 0：P 在边的左侧（逆时针方向内部）
 *   < 0：P 在边的右侧（外部）
 *   = 0：P 在边上
 *
 * 注意：
 *   - 顶点必须按同一方向（顺时针或逆时针）排列
 *   - 边界点也算在内（叉积 = 0 时）
 */

#include <iostream>
#include <vector>
using namespace std;

struct Point { float x, y; };

float cross(Point o, Point a, Point b) {
    // cross(a-o, b-o) = (a.x-o.x)*(b.y-o.y) - (a.y-o.y)*(b.x-o.x)
    return 0.0f;  // TODO
}

// TODO: 子题1 - 点是否在三角形内（含边界）
bool pointInTriangle(Point P, Point A, Point B, Point C) {
    return false;
}

// TODO: 子题2 - 点是否在凸多边形内（顶点逆时针，含边界）
bool pointInConvexPolygon(Point P, const vector<Point>& polygon) {
    return false;
}

int main() {
    // 子题1 测试
    Point A={0,0}, B={4,0}, C={2,4};

    cout << "=== 三角形测试 ===" << endl;
    cout << "Test1 内部点(2,1): " << pointInTriangle({2,1}, A, B, C)
         << "  (expected 1)" << endl;
    cout << "Test2 外部点(5,5): " << pointInTriangle({5,5}, A, B, C)
         << "  (expected 0)" << endl;
    cout << "Test3 边上点(2,0): " << pointInTriangle({2,0}, A, B, C)
         << "  (expected 1)" << endl;
    cout << "Test4 顶点(0,0):   " << pointInTriangle({0,0}, A, B, C)
         << "  (expected 1)" << endl;

    // 子题2 测试（正方形，逆时针）
    vector<Point> square = {{0,0},{4,0},{4,4},{0,4}};
    cout << "\n=== 凸多边形（正方形）测试 ===" << endl;
    cout << "Test5 内部点(2,2): " << pointInConvexPolygon({2,2}, square)
         << "  (expected 1)" << endl;
    cout << "Test6 外部点(5,2): " << pointInConvexPolygon({5,2}, square)
         << "  (expected 0)" << endl;
    cout << "Test7 边上点(4,2): " << pointInConvexPolygon({4,2}, square)
         << "  (expected 1)" << endl;

    // 正六边形测试
    float r = 2.0f;
    vector<Point> hex;
    for (int i = 0; i < 6; i++) {
        float angle = i * 3.14159f / 3;
        hex.push_back({r * cosf(angle), r * sinf(angle)});
    }
    cout << "\n=== 正六边形测试 ===" << endl;
    cout << "Test8 中心点(0,0): " << pointInConvexPolygon({0,0}, hex)
         << "  (expected 1)" << endl;
    cout << "Test9 外部点(3,0): " << pointInConvexPolygon({3,0}, hex)
         << "  (expected 0)" << endl;

    return 0;
}
