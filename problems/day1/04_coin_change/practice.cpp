/*
 * 题目：零钱兑换变种（文远知行笔试真题）
 *
 * 描述：
 *   给定硬币面额数组 coins 和目标金额 amount，
 *   求恰好凑成 amount 的最少硬币数。
 *   如果无法凑出，返回 -1。
 *   每种硬币可以使用无限次（完全背包）。
 *
 * 输入：coins = [1, 5, 10, 25], amount = 36
 * 输出：3  (25 + 10 + 1)
 *
 * 追问1：如何输出所有组合（回溯+剪枝）？
 * 追问2：如何用滚动数组优化空间至 O(amount)？
 *
 * dp 状态定义：dp[i] = 凑成金额 i 的最少硬币数
 * 转移方程：dp[i] = min(dp[i], dp[i - c] + 1)，对所有 c in coins 且 c <= i
 * 初始化：dp[0] = 0，dp[1..amount] = INF
 */

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// TODO: 实现最少硬币数
int coinChange(vector<int>& coins, int amount) {
    return -1;
}

// TODO（进阶）：输出所有可能的硬币组合（回溯法）
void coinChangeCombinations(vector<int>& coins, int amount,
                            vector<int>& current,
                            vector<vector<int>>& result) {
    // 你的代码
}

int main() {
    // 基本测试
    vector<int> c1 = {1, 5, 10, 25};
    cout << "Test1: " << coinChange(c1, 36) << "  (expected 3: 25+10+1)" << endl;

    vector<int> c2 = {2};
    cout << "Test2: " << coinChange(c2, 3) << "  (expected -1: 无法凑成)" << endl;

    vector<int> c3 = {1, 2, 5};
    cout << "Test3: " << coinChange(c3, 11) << "  (expected 3: 5+5+1)" << endl;

    vector<int> c4 = {1};
    cout << "Test4: " << coinChange(c4, 0) << "  (expected 0: 金额为0)" << endl;

    vector<int> c5 = {3, 5};
    cout << "Test5: " << coinChange(c5, 7) << "  (expected -1: 无法凑成)" << endl;

    // 进阶：输出所有组合
    cout << "\n=== 所有组合（coins={1,2,5}, amount=5）===" << endl;
    vector<int> c6 = {1, 2, 5};
    vector<int> curr;
    vector<vector<int>> res;
    coinChangeCombinations(c6, 5, curr, res);
    for (auto& combo : res) {
        for (int x : combo) cout << x << " ";
        cout << endl;
    }

    return 0;
}
