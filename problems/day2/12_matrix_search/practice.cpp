/*
 * 题目：矩阵字符串搜索（文远知行技术面真题）
 *
 * 描述：
 *   给定一个由26个小写字母构成的 m×n 矩阵，以及一个目标字符串 word。
 *   判断 word 是否存在于矩阵中：字符串中的字母必须按顺序出现在相邻格子中
 *   （上、下、左、右四个方向），同一格子不能重复使用。
 *   若存在，调用 callback 函数并传入匹配路径（坐标列表）。
 *
 * 算法（DFS + 回溯）：
 *   1. 遍历矩阵，找到与 word[0] 相同的格子作为起点
 *   2. 从起点 DFS，每步匹配 word 的下一个字符
 *   3. 用 visited[][] 标记已访问格子，回溯时恢复
 *
 * 进阶优化：
 *   - 对多个 word 同时搜索：用 Trie 前缀树存 word，剪枝无效路径
 *   - 数据量大时：将矩阵按哈希分块并行处理
 */

#include <iostream>
#include <vector>
#include <string>
#include <functional>
using namespace std;

using Path = vector<pair<int,int>>;  // 路径：坐标列表

// TODO: DFS 辅助函数
bool dfs(const vector<string>& board, const string& word,
         int r, int c, int idx, vector<vector<bool>>& visited,
         Path& path) {
    return false;
}

// TODO: 主搜索函数，若找到调用 callback(path)
bool searchWord(const vector<string>& board, const string& word,
                function<void(const Path&)> callback) {
    return false;
}

int main() {
    // 测试1：标准情况（存在）
    vector<string> board1 = {
        "ABCEF",
        "SFCSL",
        "ADAEG"
    };
    cout << "Test1 (search 'ABCCED'): ";
    bool found1 = searchWord(board1, "ABCCED", [](const Path& p) {
        cout << "FOUND at: ";
        for (auto [r,c] : p) cout << "(" << r << "," << c << ") ";
        cout << endl;
    });
    if (!found1) cout << "NOT FOUND（错误，应存在）" << endl;

    // 测试2：存在（SEE）
    cout << "Test2 (search 'SEE'): ";
    bool found2 = searchWord(board1, "SEE", [](const Path& p) {
        cout << "FOUND at: ";
        for (auto [r,c] : p) cout << "(" << r << "," << c << ") ";
        cout << endl;
    });
    if (!found2) cout << "NOT FOUND（错误，应存在）" << endl;

    // 测试3：不存在
    cout << "Test3 (search 'ABCB'): ";
    bool found3 = searchWord(board1, "ABCB", [](const Path&) {});
    cout << (found3 ? "FOUND（错误）" : "NOT FOUND（正确，不能重复使用格子）") << endl;

    // 测试4：单字符
    cout << "Test4 (search 'A'): ";
    bool found4 = searchWord(board1, "A", [](const Path& p) {
        cout << "FOUND at: (" << p[0].first << "," << p[0].second << ")";
    });
    if (found4) cout << endl;
    else cout << "NOT FOUND（错误）" << endl;

    return 0;
}
