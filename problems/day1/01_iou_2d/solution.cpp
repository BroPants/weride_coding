/*
 * 题目：2D IoU 计算 — 参考答案
 *
 * 解题思路：
 *   1. 交集矩形左上角取两框左上角的 max，右下角取 min
 *   2. 交集宽高不能为负，用 max(0, ...) 保护
 *   3. 并集 = 面积A + 面积B - 交集
 *   4. IoU = 交集 / 并集（并集为0时返回0防止除零）
 *
 * 时间复杂度：O(1)
 * 空间复杂度：O(1)
 *
 * 面试追问：
 * Q1：GIoU 是什么，有什么用？
 * A1：GIoU = IoU - (最小外接矩形面积 - 并集面积) / 最小外接矩形面积
 *     解决 IoU=0 时梯度为0的问题，适用于目标检测回归训练。
 *
 * Q2：DIoU / CIoU 呢？
 * A2：DIoU 额外惩罚中心点距离；CIoU 再加上长宽比惩罚。
 *     YOLO v4+ 使用 CIoU 作为回归损失。
 *
 * Q3：如果框不是轴对齐（有旋转角），怎么计算 IoU？
 * A3：转化为多边形求交（Sutherland-Hodgman 裁剪算法），
 *     用多边形面积公式（Shoelace）计算交集面积。
 *     详见题目17（3D IoU）。
 */

#include <iostream>
#include <array>
#include <algorithm>
using namespace std;

using Box = array<float, 4>;  // [x1, y1, x2, y2]

float computeIoU(const Box& a, const Box& b) {
    // 交集矩形
    float ix1 = max(a[0], b[0]);
    float iy1 = max(a[1], b[1]);
    float ix2 = min(a[2], b[2]);
    float iy2 = min(a[3], b[3]);

    float iw = max(0.0f, ix2 - ix1);
    float ih = max(0.0f, iy2 - iy1);
    float inter = iw * ih;

    if (inter == 0.0f) return 0.0f;

    float area_a = (a[2] - a[0]) * (a[3] - a[1]);
    float area_b = (b[2] - b[0]) * (b[3] - b[1]);
    float uni = area_a + area_b - inter;

    return inter / uni;
}

int main() {
    Box a = {1, 1, 4, 4};
    Box b = {2, 2, 5, 5};
    cout << "Test1: " << computeIoU(a, b) << "  (expected ≈ 0.2857)" << endl;

    Box c = {0, 0, 1, 1};
    Box d = {2, 2, 3, 3};
    cout << "Test2: " << computeIoU(c, d) << "  (expected 0.0)" << endl;

    Box e = {0, 0, 4, 4};
    Box f = {1, 1, 3, 3};
    cout << "Test3: " << computeIoU(e, f) << "  (expected 0.25)" << endl;

    Box g = {1, 1, 3, 3};
    Box h = {1, 1, 3, 3};
    cout << "Test4: " << computeIoU(g, h) << "  (expected 1.0)" << endl;

    Box i = {0, 0, 2, 2};
    Box j = {2, 0, 4, 2};
    cout << "Test5: " << computeIoU(i, j) << "  (expected 0.0)" << endl;

    return 0;
}
