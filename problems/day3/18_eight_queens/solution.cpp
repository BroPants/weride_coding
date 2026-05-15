/*
 * 题目：八皇后问题 — 参考答案
 *
 * 解题思路（回溯 + 位标记剪枝）：
 *   逐行放置，用3个 bool 数组标记冲突：
 *   - cols[j]     ：第 j 列是否有皇后
 *   - diag1[i-j+n-1]：主对角线（↘方向，i-j 唯一）
 *   - diag2[i+j]  ：副对角线（↙方向，i+j 唯一）
 *   当行数 row == n 时找到一个合法解。
 *
 * 时间复杂度：O(n!)（最坏），实际因剪枝远小于此
 * 空间复杂度：O(n)（递归栈 + 标记数组）
 *
 * 面试追问：
 * Q1：为什么用 i-j+n-1 标记主对角线？
 * A1：i-j 的范围是 [-(n-1), n-1]，加 n-1 偏移使其变为 [0, 2n-2]，
 *     可以作为数组下标。
 *
 * Q2：如何用位运算优化（bitboard）？
 * A2：将 cols/diag1/diag2 改为整数，用位操作标记，
 *     `availBits = fullMask & ~(cols|diag1|diag2)`
 *     每次取最低位 `pos = availBits & (-availBits)`，
 *     速度提升约3-5倍（位操作比数组访问快）。
 *
 * Q3：n=8 的答案是多少？
 * A3：92 种，这是经典结论，面试时需要能说出来。
 */

#include <iostream>
#include <vector>
using namespace std;

void solve(int row, int n,
           vector<int>& placement,
           vector<int>& cols,
           vector<int>& diag1,
           vector<int>& diag2,
           vector<vector<int>>& solutions) {
    if (row == n) {
        solutions.push_back(placement);
        return;
    }
    for (int col = 0; col < n; col++) {
        if (cols[col] || diag1[row-col+n-1] || diag2[row+col]) continue;
        cols[col] = diag1[row-col+n-1] = diag2[row+col] = 1;
        placement[row] = col;
        solve(row+1, n, placement, cols, diag1, diag2, solutions);
        cols[col] = diag1[row-col+n-1] = diag2[row+col] = 0;
    }
}

int nQueens(int n, vector<vector<int>>& solutions) {
    solutions.clear();
    vector<int> placement(n, 0);
    vector<int> cols(n,0), diag1(2*n-1,0), diag2(2*n-1,0);
    solve(0, n, placement, cols, diag1, diag2, solutions);
    return solutions.size();
}

void printBoard(const vector<int>& p) {
    int n = p.size();
    for (int r=0; r<n; r++) {
        for (int c=0; c<n; c++) cout<<(c==p[r]?"Q ":". ");
        cout << endl;
    }
    cout << endl;
}

int main() {
    vector<vector<int>> s4;
    cout << "n=4: " << nQueens(4, s4) << " 种  (expected 2)" << endl;
    for (auto& s : s4) printBoard(s);

    vector<vector<int>> s8;
    cout << "n=8: " << nQueens(8, s8) << " 种  (expected 92)" << endl;
    cout << "第一种解：" << endl;
    if (!s8.empty()) printBoard(s8[0]);

    return 0;
}
