/*
 * 题目：最小二乘直线拟合 — 参考答案
 *
 * 解题思路（正规方程）：
 *   最小化 Σ(y_i - k*x_i - b)² 对 k,b 求偏导并令其为0：
 *   ∂/∂k = -2Σx_i(y_i-k*x_i-b) = 0  →  Σx_i*y_i = k*Σx_i² + b*Σx_i
 *   ∂/∂b = -2Σ(y_i-k*x_i-b) = 0    →  Σy_i = k*Σx_i + n*b
 *
 *   联立解得：
 *   k = (N*Σxy - Σx*Σy) / (N*Σx² - (Σx)²)
 *   b = (Σy - k*Σx) / N
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 *
 * 面试追问：
 * Q1：如何处理竖线（所有点 x 几乎相同）？
 * A1：分母 N*Σx²-(Σx)² ≈ 0 时，直线退化为竖线 x=const，
 *     返回 false 或切换到 x=f(y) 的参数化形式。
 *     更通用的做法：改用总体最小二乘（TLS），最小化点到直线的垂直距离。
 *
 * Q2：如果要拟合圆弧或多项式怎么做？
 * A2：构建设计矩阵 X（多项式基），用 (XᵀX)⁻¹Xᵀy 求解。
 *     车道线拟合通常用 2次或3次多项式：y = ax² + bx + c。
 *
 * Q3：RANSAC 与最小二乘的区别？
 * A3：最小二乘对离群点（outlier）敏感；
 *     RANSAC 通过随机采样找到拟合大多数点的模型，鲁棒性更好。
 *     点云平面拟合通常用 RANSAC。
 */

#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

struct Point { float x, y; };
struct Line  { float k, b; };

bool fitLine(const vector<Point>& pts, Line& result) {
    int n = pts.size();
    if (n < 2) return false;

    float sum_x=0, sum_y=0, sum_xy=0, sum_xx=0;
    for (auto& p : pts) {
        sum_x  += p.x;
        sum_y  += p.y;
        sum_xy += p.x * p.y;
        sum_xx += p.x * p.x;
    }

    float denom = n * sum_xx - sum_x * sum_x;
    if (fabsf(denom) < 1e-6f) return false;  // 退化为竖线

    result.k = (n * sum_xy - sum_x * sum_y) / denom;
    result.b = (sum_y - result.k * sum_x) / n;
    return true;
}

float rmse(const vector<Point>& pts, const Line& line) {
    float sum = 0;
    for (auto& p : pts) {
        float err = p.y - (line.k * p.x + line.b);
        sum += err * err;
    }
    return sqrtf(sum / pts.size());
}

int main() {
    vector<Point> p1={{0,1},{1,3},{2,5},{3,7},{4,9}};
    Line l1; fitLine(p1,l1);
    printf("Test1: k=%.2f b=%.2f  (expected k=2.0 b=1.0)\n", l1.k, l1.b);

    vector<Point> p2={{0,2.1f},{1,4.9f},{2,8.0f},{3,11.1f},{4,13.9f}};
    Line l2; fitLine(p2,l2);
    printf("Test2: k=%.2f b=%.2f  RMSE=%.4f\n", l2.k, l2.b, rmse(p2,l2));

    vector<Point> p3={{0,5},{1,5},{2,5},{3,5}};
    Line l3; fitLine(p3,l3);
    printf("Test3: k=%.2f b=%.2f  (expected k=0.0 b=5.0)\n", l3.k, l3.b);

    vector<Point> p4={{1,2}};
    Line l4; bool ok4=fitLine(p4,l4);
    cout << "Test4: " << (ok4?"错误":"正确（点数不足）") << endl;

    return 0;
}
