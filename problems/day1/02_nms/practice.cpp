/*
 * 题目：NMS 非极大值抑制（Non-Maximum Suppression）
 *
 * 描述：
 *   目标检测后会产生大量重叠候选框，NMS 用于筛选出最优框。
 *   算法流程：
 *     1. 按 score 降序排列所有框
 *     2. 选取当前最高分框，加入结果
 *     3. 计算其余框与当前框的 IoU
 *     4. 删除 IoU > threshold 的框（认为它们与当前框重复）
 *     5. 重复步骤2，直到无框剩余
 *
 * 输入：
 *   boxes     : N×4 矩形框 [x1,y1,x2,y2]
 *   scores    : N 个置信度分数
 *   threshold : IoU 阈值，通常 0.5
 *
 * 输出：保留框的下标列表（按 score 从高到低）
 *
 * 示例：
 *   boxes  = {{0,0,4,4},{1,1,5,5},{10,10,14,14}}
 *   scores = {0.9, 0.75, 0.8}
 *   threshold = 0.5
 *   结果：[0, 2]（框0和框1重叠，保留更高分的框0；框2独立保留）
 */

#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
using namespace std;

using Box = array<float, 4>;

// TODO: 复用 IoU 计算（可直接内联实现）
float iou(const Box& a, const Box& b) {
    return 0.0f;
}

// TODO: 实现 NMS
vector<int> nms(const vector<Box>& boxes,
                const vector<float>& scores,
                float threshold) {
    vector<int> result;
    // 你的代码
    return result;
}

int main() {
    // 测试1：基本情况，框0和框1重叠，框2独立
    vector<Box> boxes1 = {
        {0, 0, 4, 4},
        {1, 1, 5, 5},
        {10, 10, 14, 14}
    };
    vector<float> scores1 = {0.9f, 0.75f, 0.8f};
    auto r1 = nms(boxes1, scores1, 0.5f);
    cout << "Test1 (expected [0, 2]): ";
    for (int i : r1) cout << i << " ";
    cout << endl;

    // 测试2：所有框互不重叠
    vector<Box> boxes2 = {
        {0,  0,  2,  2},
        {5,  5,  7,  7},
        {10, 10, 12, 12}
    };
    vector<float> scores2 = {0.8f, 0.9f, 0.7f};
    auto r2 = nms(boxes2, scores2, 0.5f);
    cout << "Test2 (expected [1, 0, 2]): ";
    for (int i : r2) cout << i << " ";
    cout << endl;

    // 测试3：所有框完全重叠，只保留最高分
    vector<Box> boxes3 = {
        {0, 0, 4, 4},
        {0, 0, 4, 4},
        {0, 0, 4, 4}
    };
    vector<float> scores3 = {0.7f, 0.9f, 0.8f};
    auto r3 = nms(boxes3, scores3, 0.5f);
    cout << "Test3 (expected [1]): ";
    for (int i : r3) cout << i << " ";
    cout << endl;

    return 0;
}
