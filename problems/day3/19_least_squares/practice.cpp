/*
 * 题目：最小二乘直线拟合（文远知行感知面试真题）
 *
 * 描述：
 *   给定 N 个二维点 {(x_i, y_i)}，找到一条直线 y = kx + b，
 *   使所有点到直线的垂直距离平方和最小（最小二乘法）。
 *
 * 正规方程（Normal Equation）：
 *   k = (N·Σx_i·y_i - Σx_i·Σy_i) / (N·Σx_i² - (Σx_i)²)
 *   b = (Σy_i - k·Σx_i) / N
 *
 * 自动驾驶应用：
 *   - 点云地面点拟合平面
 *   - 车道线拟合（多项式回归）
 *   - 雷达目标轨迹平滑
 *
 * 追问：垂直线（Σx_i²-(Σx_i/N)²≈0）怎么处理？
 *   → 改用总体最小二乘（TLS）或 PCA 主成分方向
 */

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

struct Point { float x, y; };
struct Line  { float k, b; };  // y = kx + b

// TODO: 最小二乘直线拟合
//       若点数 < 2 或退化（竖线）返回 false
bool fitLine(const vector<Point>& points, Line& result) {
    return false;
}

// TODO: 计算点到直线 y=kx+b 的 RMSE（均方根误差）
float rmse(const vector<Point>& points, const Line& line) {
    return 0.0f;
}

int main() {
    // 测试1：完美直线 y = 2x + 1
    vector<Point> pts1 = {{0,1},{1,3},{2,5},{3,7},{4,9}};
    Line l1;
    if (fitLine(pts1, l1))
        printf("Test1: y = %.2fx + %.2f  (expected k=2.0, b=1.0)\n", l1.k, l1.b);

    // 测试2：带噪声的直线 y ≈ 3x + 2
    vector<Point> pts2 = {{0,2.1f},{1,4.9f},{2,8.0f},{3,11.1f},{4,13.9f}};
    Line l2;
    if (fitLine(pts2, l2)) {
        printf("Test2: y = %.2fx + %.2f  (expected k≈3.0, b≈2.0)\n", l2.k, l2.b);
        printf("  RMSE = %.4f  (expected ≈ 0.09)\n", rmse(pts2, l2));
    }

    // 测试3：水平线 y = 5
    vector<Point> pts3 = {{0,5},{1,5},{2,5},{3,5}};
    Line l3;
    if (fitLine(pts3, l3))
        printf("Test3: y = %.2fx + %.2f  (expected k=0.0, b=5.0)\n", l3.k, l3.b);

    // 测试4：点数不足（< 2）
    vector<Point> pts4 = {{1, 2}};
    Line l4;
    bool ok4 = fitLine(pts4, l4);
    cout << "Test4: " << (ok4 ? "错误（应返回false）" : "正确（点数不足返回false）") << endl;

    // 测试5：接近竖线的情况（应检测到退化）
    vector<Point> pts5 = {{1.0f,0},{1.001f,1},{1.002f,2},{1.003f,3}};
    Line l5;
    bool ok5 = fitLine(pts5, l5);
    if (ok5) printf("Test5 (near vertical): k=%.1f  (斜率非常大)\n", l5.k);

    return 0;
}
