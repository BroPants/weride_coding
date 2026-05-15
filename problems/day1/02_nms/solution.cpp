/*
 * 题目：NMS 非极大值抑制 — 参考答案
 *
 * 解题思路：
 *   贪心策略：分数最高的框最可能是真实目标，以它为基准剔除高度重叠的框。
 *   步骤：
 *   1. 对 scores 建索引并按降序排序
 *   2. 取出当前最高分框，加入 keep 列表
 *   3. 计算其与剩余所有框的 IoU
 *   4. 将 IoU > threshold 的框从候选集中移除
 *   5. 重复 2-4，直到候选集为空
 *
 * 时间复杂度：O(n² )，n 为框数（排序 O(nlogn) + 两两比较 O(n²)）
 * 空间复杂度：O(n)
 *
 * 面试追问：
 * Q1：NMS 有什么缺点？
 * A1：对密集目标（人群、车队）容易漏检。当两个真实目标的框高度重叠时，
 *     低分框会被错误删除。
 *
 * Q2：Soft-NMS 是什么？
 * A2：不直接删除高 IoU 框，而是对其 score 进行惩罚衰减（线性或高斯），
 *     最后按阈值过滤，对密集目标效果更好。
 *
 * Q3：如何并行化 NMS？
 * A3：GPU NMS：每对框的 IoU 计算可以并行；
 *     Matrix NMS（SOLOv2）：用矩阵操作一次完成所有抑制。
 */

#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <numeric>
using namespace std;

using Box = array<float, 4>;

float iou(const Box& a, const Box& b) {
    float ix1 = max(a[0], b[0]), iy1 = max(a[1], b[1]);
    float ix2 = min(a[2], b[2]), iy2 = min(a[3], b[3]);
    float iw = max(0.0f, ix2 - ix1);
    float ih = max(0.0f, iy2 - iy1);
    float inter = iw * ih;
    if (inter == 0.0f) return 0.0f;
    float ua = (a[2]-a[0])*(a[3]-a[1]) + (b[2]-b[0])*(b[3]-b[1]) - inter;
    return inter / ua;
}

vector<int> nms(const vector<Box>& boxes,
                const vector<float>& scores,
                float threshold) {
    int n = boxes.size();
    // 1. 按 score 降序排序索引
    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(),
         [&](int a, int b){ return scores[a] > scores[b]; });

    vector<bool> removed(n, false);
    vector<int> keep;

    for (int i = 0; i < n; i++) {
        if (removed[idx[i]]) continue;
        keep.push_back(idx[i]);
        // 抑制与当前框高度重叠的后续框
        for (int j = i + 1; j < n; j++) {
            if (!removed[idx[j]] &&
                iou(boxes[idx[i]], boxes[idx[j]]) > threshold) {
                removed[idx[j]] = true;
            }
        }
    }
    return keep;
}

int main() {
    vector<Box> boxes1 = {{0,0,4,4},{1,1,5,5},{10,10,14,14}};
    vector<float> scores1 = {0.9f, 0.75f, 0.8f};
    auto r1 = nms(boxes1, scores1, 0.5f);
    cout << "Test1 (expected [0, 2]): ";
    for (int i : r1) cout << i << " ";
    cout << endl;

    vector<Box> boxes2 = {{0,0,2,2},{5,5,7,7},{10,10,12,12}};
    vector<float> scores2 = {0.8f, 0.9f, 0.7f};
    auto r2 = nms(boxes2, scores2, 0.5f);
    cout << "Test2 (expected [1, 0, 2]): ";
    for (int i : r2) cout << i << " ";
    cout << endl;

    vector<Box> boxes3 = {{0,0,4,4},{0,0,4,4},{0,0,4,4}};
    vector<float> scores3 = {0.7f, 0.9f, 0.8f};
    auto r3 = nms(boxes3, scores3, 0.5f);
    cout << "Test3 (expected [1]): ";
    for (int i : r3) cout << i << " ";
    cout << endl;

    return 0;
}
