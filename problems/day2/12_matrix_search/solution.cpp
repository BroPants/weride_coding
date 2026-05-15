/*
 * 题目：矩阵字符串搜索 — 参考答案
 *
 * 解题思路（DFS + 回溯）：
 *   1. 遍历矩阵找首字母起点
 *   2. 四方向 DFS，用 visited[][] 标记防止重复
 *   3. 匹配到最后一个字符时记录路径，调用 callback
 *   4. 回溯时恢复 visited 状态
 *
 * 时间复杂度：O(m*n * 4^L)，L 为单词长度（最坏情况）
 * 空间复杂度：O(L)（递归栈 + 路径）
 *
 * 面试追问：
 * Q1：多个单词同时搜索如何优化？
 * A1：用 Trie 前缀树存储所有单词，DFS 时同时在 Trie 上走，
 *     一旦当前前缀不在 Trie 中则剪枝。
 *     参考 LeetCode 212（单词搜索 II）。
 *
 * Q2：如何处理大规模矩阵（超过内存）？
 * A2：将矩阵按哈希取模分块，每块独立搜索，
 *     块边界的跨块匹配单独处理。
 *
 * Q3：回溯时为什么要恢复 visited？
 * A3：不同的路径可能经过同一格子，若不恢复则该格子被永久标记，
 *     导致其他路径无法使用它，产生漏解。
 */

#include <iostream>
#include <vector>
#include <string>
#include <functional>
using namespace std;

using Path = vector<pair<int,int>>;
const int dx[] = {-1, 1, 0, 0};
const int dy[] = {0, 0, -1, 1};

bool dfs(const vector<string>& board, const string& word,
         int r, int c, int idx,
         vector<vector<bool>>& visited, Path& path) {
    if (idx == (int)word.size()) return true;

    int rows = board.size(), cols = board[0].size();
    if (r < 0 || r >= rows || c < 0 || c >= cols) return false;
    if (visited[r][c] || board[r][c] != word[idx]) return false;

    visited[r][c] = true;
    path.push_back({r, c});

    for (int d = 0; d < 4; d++) {
        if (dfs(board, word, r+dx[d], c+dy[d], idx+1, visited, path))
            return true;
    }

    // 回溯
    visited[r][c] = false;
    path.pop_back();
    return false;
}

bool searchWord(const vector<string>& board, const string& word,
                function<void(const Path&)> callback) {
    if (board.empty() || word.empty()) return false;
    int rows = board.size(), cols = board[0].size();
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (board[r][c] == word[0]) {
                Path path;
                if (dfs(board, word, r, c, 0, visited, path)) {
                    callback(path);
                    return true;
                }
            }
        }
    }
    return false;
}

int main() {
    vector<string> board = {"ABCEF","SFCSL","ADAEG"};

    cout << "Test1 (ABCCED): ";
    searchWord(board, "ABCCED", [](const Path& p) {
        cout << "FOUND: ";
        for (auto [r,c] : p) cout<<"("<<r<<","<<c<<") ";
        cout << endl;
    });

    cout << "Test2 (SEE): ";
    searchWord(board, "SEE", [](const Path& p) {
        cout << "FOUND: ";
        for (auto [r,c] : p) cout<<"("<<r<<","<<c<<") ";
        cout << endl;
    });

    cout << "Test3 (ABCB): ";
    bool f = searchWord(board, "ABCB", [](const Path&){});
    cout << (f ? "FOUND（错误）" : "NOT FOUND（正确）") << endl;

    cout << "Test4 (A): ";
    searchWord(board, "A", [](const Path& p) {
        cout << "FOUND at (" << p[0].first << "," << p[0].second << ")" << endl;
    });

    return 0;
}
