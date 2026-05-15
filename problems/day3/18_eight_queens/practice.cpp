/*
 * 题目：八皇后问题（文远知行笔试真题，C++ 实现）
 *
 * 描述：
 *   在 8×8 的棋盘上放置 8 个皇后，使任意两个皇后都不在同一行、
 *   同一列或同一对角线上。求所有合法摆法的数量，并输出其中一种解。
 *
 * 答案：共 92 种解法。
 *
 * 算法（回溯 + 剪枝）：
 *   逐行放置皇后，对每行枚举列，用3个数组标记冲突：
 *   - cols[j]：第 j 列是否被占用
 *   - diag1[i-j+7]：主对角线（右斜，i-j 唯一标识）
 *   - diag2[i+j]：副对角线（左斜，i+j 唯一标识）
 *
 * 时间复杂度：O(n!) 最坏情况（剪枝后实际远小于此）
 * 空间复杂度：O(n)
 */

#include <iostream>
#include <vector>
using namespace std;

int totalSolutions = 0;
vector<vector<int>> allSolutions;  // 每个解：position[row] = col

// TODO: 回溯求解（逐行放置）
void solve(int row, vector<int>& placement,
           vector<int>& cols, vector<int>& diag1, vector<int>& diag2) {
    // 你的代码
}

// TODO: 调用入口，返回所有解
int nQueens(int n, vector<vector<int>>& solutions) {
    return 0;
}

// 打印棋盘
void printBoard(const vector<int>& placement) {
    int n = placement.size();
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++)
            cout << (c == placement[r] ? "Q " : ". ");
        cout << endl;
    }
    cout << endl;
}

int main() {
    // 测试 n=4（有2种解）
    vector<vector<int>> sol4;
    int cnt4 = nQueens(4, sol4);
    cout << "n=4: " << cnt4 << " 种解  (expected 2)" << endl;
    for (auto& s : sol4) printBoard(s);

    // 测试 n=8（有92种解）
    vector<vector<int>> sol8;
    int cnt8 = nQueens(8, sol8);
    cout << "n=8: " << cnt8 << " 种解  (expected 92)" << endl;
    cout << "第一种解：" << endl;
    if (!sol8.empty()) printBoard(sol8[0]);

    return 0;
}
