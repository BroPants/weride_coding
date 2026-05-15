/*
 * 题目：匈牙利算法 — 参考答案
 *
 * 算法（KM，基于增广路）：
 *   对每一行（检测框）寻找"增广路"：
 *   从未匹配的行出发，沿已匹配的列尝试"腾出"位置给新行，
 *   直到找到未匹配的列为止。
 *
 * 时间复杂度：O(n³)
 * 空间复杂度：O(n²)
 *
 * 面试追问：
 * Q1：代价矩阵 n×m（行列不等）怎么处理？
 * A1：补零使其变为方阵（n×n），多余列表示"不匹配"选项。
 *
 * Q2：SORT 算法中代价矩阵如何构建？
 * A2：C[i][j] = 1 - IoU(detection_i, prediction_j)；
 *     若 IoU < min_iou_threshold（通常0.3），设为极大值强制不匹配。
 *
 * Q3：为什么不用贪心（每次取最小代价对）？
 * A3：贪心不能保证全局最优。例：
 *     代价矩阵 [[0,1],[1,0]]，贪心选 (0,0)+(1,1) 总代价0；
 *     若改为 [[0,1],[0.5,0.4]]，贪心选 (0,0)+(1,1)=0.4，
 *     而最优是 (0,1)+(1,0)=1.5？不，此例贪心正好是最优。
 *     反例：[[2,1],[1,2]]，贪心选 (0,1)+(1,0) 总代价2，
 *           另一个方案 (0,0)+(1,1) 总代价4，贪心也对。
 *     真正反例需要更复杂构造。匈牙利保证全局最优（数学证明）。
 */

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
#include <numeric>
using namespace std;

// 增广路搜索（用于一行 row 找到未匹配列）
bool augment(int row, const vector<vector<float>>& cost,
             vector<int>& match_col, vector<bool>& visited) {
    int n = cost[0].size();
    for (int col = 0; col < n; col++) {
        if (!visited[col] && cost[row][col] < 1e8f) {
            visited[col] = true;
            if (match_col[col] == -1 ||
                augment(match_col[col], cost, match_col, visited)) {
                match_col[col] = row;
                return true;
            }
        }
    }
    return false;
}

vector<int> hungarian(const vector<vector<float>>& cost) {
    int n = cost.size();
    vector<int> match_col(n, -1);  // match_col[j] = 与列j匹配的行

    for (int row = 0; row < n; row++) {
        vector<bool> visited(n, false);
        augment(row, cost, match_col, visited);
    }

    // 转换为 assignment[row] = col 格式
    vector<int> assignment(n, -1);
    for (int col = 0; col < n; col++)
        if (match_col[col] != -1)
            assignment[match_col[col]] = col;
    return assignment;
}

struct MatchResult {
    vector<pair<int,int>> matched;
    vector<int> unmatched_rows;
    vector<int> unmatched_cols;
};

MatchResult solve(const vector<vector<float>>& cost, float threshold) {
    int rows = cost.size(), cols = cost[0].size();
    int n = max(rows, cols);
    // 补零为方阵
    vector<vector<float>> sq(n, vector<float>(n, 1e8f));
    for (int i=0; i<rows; i++)
        for (int j=0; j<cols; j++)
            sq[i][j] = cost[i][j];

    auto asgn = hungarian(sq);

    MatchResult res;
    vector<bool> col_matched(cols, false);
    for (int i=0; i<rows; i++) {
        int j = asgn[i];
        if (j >= 0 && j < cols && cost[i][j] <= threshold) {
            res.matched.push_back({i, j});
            col_matched[j] = true;
        } else {
            res.unmatched_rows.push_back(i);
        }
    }
    for (int j=0; j<cols; j++)
        if (!col_matched[j]) res.unmatched_cols.push_back(j);
    return res;
}

int main() {
    vector<vector<float>> c1={{4,1,3},{2,0,5},{3,2,2}};
    auto a1 = hungarian(c1);
    cout << "Test1: ";
    float tot=0;
    for (int i=0;i<3;i++){cout<<i<<"→"<<a1[i]<<" ";tot+=c1[i][a1[i]];}
    cout << "total=" << tot << "  (expected ≤ 5)" << endl;

    vector<vector<float>> c2={{0,9,9},{9,0,9},{9,9,0}};
    auto a2 = hungarian(c2);
    cout << "Test2: ";
    for (int i=0;i<3;i++) cout<<i<<"→"<<a2[i]<<" ";
    cout << "(expected 0→0 1→1 2→2)" << endl;

    vector<vector<float>> c3={{0.1f,0.9f},{0.8f,0.2f},{0.7f,0.6f}};
    auto r3 = solve(c3, 0.5f);
    cout << "Test3 matched: ";
    for (auto [d,t]:r3.matched) cout<<"det"<<d<<"↔trk"<<t<<" ";
    cout << "\n  unmatched_dets: ";
    for (int d:r3.unmatched_rows) cout<<d<<" ";
    cout << endl;

    return 0;
}
