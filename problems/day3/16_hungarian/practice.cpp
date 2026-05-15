/*
 * 题目：匈牙利算法 / KM算法（多目标跟踪关联）
 *
 * 描述：
 *   在多目标跟踪（MOT）中，每帧需要将 M 个检测框（Detections）
 *   与 N 个已有跟踪器（Trackers）做最优一对一关联。
 *   使用代价矩阵 C[M][N]（通常 C[i][j] = 1 - IoU(det_i, trk_j)）。
 *   目标：找到使总代价最小的完美匹配（或最大权匹配）。
 *
 * 算法：匈牙利算法（KM算法），时间复杂度 O(n³)
 *
 * 输出：
 *   matched：配对的 (detection_idx, tracker_idx) 列表
 *   unmatched_dets：未匹配的检测框（可能是新目标）
 *   unmatched_trks：未匹配的跟踪器（目标消失）
 *
 * 本题实现简化版本：给定 n×n 代价矩阵，输出最优全匹配方案。
 *
 * SORT 算法流程（供口述）：
 *   1. 卡尔曼预测所有 tracker 的位置
 *   2. 构建代价矩阵（1 - IoU）
 *   3. 匈牙利算法关联
 *   4. IoU < 阈值的配对视为未匹配
 *   5. 未匹配检测框创建新 tracker
 *   6. 未匹配 tracker 连续消失超过阈值则删除
 */

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

// TODO: 实现匈牙利算法（最小代价完美匹配）
// 输入：n×n 代价矩阵 cost
// 输出：assignment[i] = j 表示行 i 分配给列 j，未匹配为 -1
vector<int> hungarian(const vector<vector<float>>& cost) {
    int n = cost.size();
    vector<int> assignment(n, -1);
    // 你的代码
    return assignment;
}

// 简化版：n×m 矩阵（n≤m）的最优匹配（用于 SORT 场景）
struct MatchResult {
    vector<pair<int,int>> matched;
    vector<int> unmatched_rows;
    vector<int> unmatched_cols;
};

MatchResult solve(const vector<vector<float>>& cost, float threshold = 0.5f) {
    MatchResult result;
    // 你的代码
    return result;
}

int main() {
    // 测试1：3×3 代价矩阵
    // 最优匹配：0→2(代价1), 1→0(代价2), 2→1(代价2)  总代价=5
    // 或：     0→2(1), 1→1(3), 2→0(3)  总代价=7
    // 最优应选第一种
    vector<vector<float>> cost1 = {
        {4, 1, 3},
        {2, 0, 5},
        {3, 2, 2}
    };
    auto a1 = hungarian(cost1);
    cout << "Test1 assignment: ";
    for (int i=0; i<3; i++) cout << i << "→" << a1[i] << " ";
    float total = 0;
    for (int i=0; i<3; i++) if(a1[i]>=0) total += cost1[i][a1[i]];
    cout << "\n  total cost=" << total << "  (expected ≤ 5)" << endl;

    // 测试2：对角线最优（代价矩阵对角线为0）
    vector<vector<float>> cost2 = {
        {0, 9, 9},
        {9, 0, 9},
        {9, 9, 0}
    };
    auto a2 = hungarian(cost2);
    cout << "\nTest2: ";
    for (int i=0; i<3; i++) cout << i << "→" << a2[i] << " ";
    cout << "\n  (expected 0→0, 1→1, 2→2)" << endl;

    // 测试3：SORT 场景（3个检测框，2个跟踪器）
    cout << "\nTest3 SORT 场景（3det×2trk，代价=1-IoU）:" << endl;
    vector<vector<float>> cost3 = {
        {0.1f, 0.9f},  // det0 与 trk0 高IoU，与 trk1 低IoU
        {0.8f, 0.2f},  // det1 与 trk1 高IoU
        {0.7f, 0.6f}   // det2 两者IoU都不高
    };
    auto r3 = solve(cost3, 0.5f);
    cout << "  matched: ";
    for (auto [d,t] : r3.matched) cout << "det"<<d<<"↔trk"<<t << " ";
    cout << "\n  unmatched_dets: ";
    for (int d : r3.unmatched_rows) cout << d << " ";
    cout << "\n  (expected det0↔trk0, det1↔trk1, det2 unmatched)" << endl;

    return 0;
}
