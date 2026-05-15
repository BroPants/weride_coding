/*
 * 题目：线段相交判断 + 交点坐标（文远知行高频几何题）
 *
 * 描述：
 *   给定二维平面上两条线段 AB 和 CD，判断它们是否相交。
 *   若相交，返回 true 并输出交点坐标；否则返回 false。
 *
 * 方法：参数方程法
 *   线段AB上任意点：P(t) = A + t*(B-A)，t ∈ [0,1]
 *   线段CD上任意点：Q(s) = C + s*(D-C)，s ∈ [0,1]
 *   联立 P(t) = Q(s) 解出 t, s
 *   若 t∈[0,1] 且 s∈[0,1]，则相交，交点 = A + t*(B-A)
 *
 * 边界情况（必须处理）：
 *   1. 线段平行（分母=0，叉积=0）
 *   2. 线段共线但不重叠
 *   3. 端点恰好落在另一线段上
 *   4. 浮点精度问题（使用 EPSILON）
 *
 * 输入：4个点 A, B, C, D（每个点有 x, y 坐标）
 * 输出：是否相交；若相交，返回交点 (px, py)
 */

#include <iostream>
#include <cmath>
using namespace std;

const float EPSILON = 1e-9f;

struct Point {
    float x, y;
};

// TODO: 计算二维叉积 cross(v1, v2)
float cross(Point v1, Point v2) {
    return 0.0f;
}

// TODO: 判断线段 AB 和 CD 是否相交
//       若相交，将交点存入 result 并返回 true
bool segmentIntersect(Point A, Point B, Point C, Point D, Point& result) {
    return false;
}

int main() {
    Point result;

    // 测试1：正常相交
    Point A1={0,0}, B1={4,4}, C1={0,4}, D1={4,0};
    if (segmentIntersect(A1, B1, C1, D1, result))
        cout << "Test1: (" << result.x << "," << result.y << ")  (expected (2,2))" << endl;
    else
        cout << "Test1: 不相交（错误）" << endl;

    // 测试2：平行不相交
    Point A2={0,0}, B2={4,0}, C2={0,2}, D2={4,2};
    if (segmentIntersect(A2, B2, C2, D2, result))
        cout << "Test2: 相交（错误）" << endl;
    else
        cout << "Test2: 平行不相交（正确）" << endl;

    // 测试3：端点相交（T型）
    Point A3={0,1}, B3={4,1}, C3={2,0}, D3={2,2};
    if (segmentIntersect(A3, B3, C3, D3, result))
        cout << "Test3: (" << result.x << "," << result.y << ")  (expected (2,1))" << endl;
    else
        cout << "Test3: 不相交（错误）" << endl;

    // 测试4：线段不够长，延长线相交但线段不相交
    Point A4={0,0}, B4={1,1}, C4={2,0}, D4={3,1};
    if (segmentIntersect(A4, B4, C4, D4, result))
        cout << "Test4: 相交（错误）" << endl;
    else
        cout << "Test4: 不相交（正确）" << endl;

    // 测试5：端点恰好重合
    Point A5={0,0}, B5={2,2}, C5={2,2}, D5={4,0};
    if (segmentIntersect(A5, B5, C5, D5, result))
        cout << "Test5: (" << result.x << "," << result.y << ")  (expected (2,2))" << endl;
    else
        cout << "Test5: 不相交（错误）" << endl;

    return 0;
}
