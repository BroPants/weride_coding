/*
 * 题目：2D IoU 计算（Intersection over Union）
 *
 * 描述：
 *   给定两个轴对齐矩形框（Axis-Aligned Bounding Box），格式为
 *   [x1, y1, x2, y2]（左上角坐标 + 右下角坐标），计算它们的 IoU。
 *
 * 输入：两个 Box（各4个 float）
 * 输出：float，IoU 值，范围 [0.0, 1.0]
 *
 * 示例：
 *   box_a = {1, 1, 4, 4}  面积 = 9
 *   box_b = {2, 2, 5, 5}  面积 = 9
 *   交集  = {2, 2, 4, 4}  面积 = 4
 *   并集  = 9 + 9 - 4 = 14
 *   IoU   = 4 / 14 ≈ 0.2857
 *
 * 约束：保证 x1 < x2，y1 < y2；无交叠时返回 0.0
 */

#include <iostream>
#include <array>
#include <algorithm>
using namespace std;

using Box = array<float, 4>;  // [x1, y1, x2, y2]

// TODO: 计算两个 AABB 的交集面积
float intersectionArea(const Box& a, const Box& b) {
    return 0.0f;
}

// TODO: 计算 IoU
float computeIoU(const Box& a, const Box& b) {
    return 0.0f;
}

int main() {
    // 测试1：部分重叠
    Box a = {1, 1, 4, 4};
    Box b = {2, 2, 5, 5};
    cout << "Test1: " << computeIoU(a, b) << "  (expected ≈ 0.2857)" << endl;

    // 测试2：完全不重叠
    Box c = {0, 0, 1, 1};
    Box d = {2, 2, 3, 3};
    cout << "Test2: " << computeIoU(c, d) << "  (expected 0.0)" << endl;

    // 测试3：完全包含（小框在大框内）
    Box e = {0, 0, 4, 4};
    Box f = {1, 1, 3, 3};
    cout << "Test3: " << computeIoU(e, f) << "  (expected 0.25)" << endl;

    // 测试4：完全相同
    Box g = {1, 1, 3, 3};
    Box h = {1, 1, 3, 3};
    cout << "Test4: " << computeIoU(g, h) << "  (expected 1.0)" << endl;

    // 测试5：仅边界接触（交集面积=0）
    Box i = {0, 0, 2, 2};
    Box j = {2, 0, 4, 2};
    cout << "Test5: " << computeIoU(i, j) << "  (expected 0.0)" << endl;

    return 0;
}
