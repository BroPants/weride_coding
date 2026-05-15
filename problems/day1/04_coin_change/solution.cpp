/*
 * 题目：零钱兑换变种 — 参考答案
 *
 * 解题思路（完全背包 DP）：
 *   dp[i] = 凑成金额 i 的最少硬币数
 *   初始化：dp[0]=0，dp[1..amount]=INF
 *   转移：dp[i] = min(dp[i], dp[i-c]+1)，对所有 c<=i
 *   最终：dp[amount] == INF 则返回 -1
 *
 * 时间复杂度：O(amount × coins.size())
 * 空间复杂度：O(amount)（滚动数组优化后）
 *
 * 面试追问：
 * Q1：为什么外层循环金额、内层循环硬币（而不反过来）？
 * A1：完全背包问题每种物品可用多次，外层金额从小到大保证每种硬币
 *     可被重复使用。若外层硬币、内层金额，同样正确（完全背包等价）。
 *
 * Q2：如何输出所有组合？
 * A2：回溯法：从大面额硬币开始，尝试每种数量，递归到 amount=0 时记录。
 *     用 current 栈跟踪当前选择，剪枝：当前剩余金额 < 0 时退出。
 *
 * Q3：如果求凑法总数（不是最少）怎么变？
 * A3：dp[i] += dp[i-c]（完全背包方案数），dp[0]=1。
 */

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INT_MAX);
    dp[0] = 0;
    for (int i = 1; i <= amount; i++) {
        for (int c : coins) {
            if (c <= i && dp[i - c] != INT_MAX) {
                dp[i] = min(dp[i], dp[i - c] + 1);
            }
        }
    }
    return dp[amount] == INT_MAX ? -1 : dp[amount];
}

// 输出所有组合（回溯，硬币从大到小减少重复枚举）
void backtrack(vector<int>& coins, int amount, int idx,
               vector<int>& curr, vector<vector<int>>& res) {
    if (amount == 0) { res.push_back(curr); return; }
    for (int i = idx; i < (int)coins.size(); i++) {
        if (coins[i] <= amount) {
            curr.push_back(coins[i]);
            backtrack(coins, amount - coins[i], i, curr, res);
            curr.pop_back();
        }
    }
}

void coinChangeCombinations(vector<int>& coins, int amount,
                            vector<int>& current,
                            vector<vector<int>>& result) {
    backtrack(coins, amount, 0, current, result);
}

int main() {
    vector<int> c1 = {1, 5, 10, 25};
    cout << "Test1: " << coinChange(c1, 36) << "  (expected 3)" << endl;

    vector<int> c2 = {2};
    cout << "Test2: " << coinChange(c2, 3) << "  (expected -1)" << endl;

    vector<int> c3 = {1, 2, 5};
    cout << "Test3: " << coinChange(c3, 11) << "  (expected 3)" << endl;

    vector<int> c4 = {1};
    cout << "Test4: " << coinChange(c4, 0) << "  (expected 0)" << endl;

    vector<int> c5 = {3, 5};
    cout << "Test5: " << coinChange(c5, 7) << "  (expected -1)" << endl;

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
