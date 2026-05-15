/*
 * 题目：跳跃游戏 I & II — 参考答案
 *
 * 题目I 解题思路（贪心）：
 *   维护 maxReach = 当前能到达的最远位置。
 *   遍历 i：若 i > maxReach 则无法到达；否则更新 maxReach = max(maxReach, i+nums[i])。
 *   时间 O(n)，空间 O(1)。
 *
 * 题目II 解题思路（区间贪心）：
 *   维护 curEnd（当前跳的覆盖边界）和 farthest（下一跳最远）。
 *   遍历 i：更新 farthest = max(farthest, i+nums[i])。
 *   当 i == curEnd 时（当前跳结束），step++，curEnd = farthest。
 *   不需要遍历最后一个元素（已经到达）。
 *   时间 O(n)，空间 O(1)。
 *
 * 面试追问：
 * Q1：题目II 能用 DP 吗？
 * A1：可以，dp[i]=到达i的最少跳数，但 O(n²)。贪心更优。
 *
 * Q2：如果每次必须恰好跳 nums[i] 步（不能少跳）怎么做？
 * A2：变为 BFS/DP，从 0 出发只能精确跳 nums[i] 步，
 *     用 set 或 visited 数组避免重复访问。
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool canJump(vector<int>& nums) {
    int maxReach = 0;
    for (int i = 0; i < (int)nums.size(); i++) {
        if (i > maxReach) return false;
        maxReach = max(maxReach, i + nums[i]);
    }
    return true;
}

int jump(vector<int>& nums) {
    int n = nums.size();
    if (n <= 1) return 0;
    int steps = 0, curEnd = 0, farthest = 0;
    for (int i = 0; i < n - 1; i++) {
        farthest = max(farthest, i + nums[i]);
        if (i == curEnd) {
            steps++;
            curEnd = farthest;
            if (curEnd >= n - 1) break;
        }
    }
    return steps;
}

int main() {
    vector<int> n1 = {2, 3, 1, 1, 4};
    cout << "I-Test1: " << canJump(n1) << "  (expected 1)" << endl;

    vector<int> n2 = {3, 2, 1, 0, 4};
    cout << "I-Test2: " << canJump(n2) << "  (expected 0)" << endl;

    vector<int> n3 = {0};
    cout << "I-Test3: " << canJump(n3) << "  (expected 1)" << endl;

    vector<int> n4 = {1, 0, 0};
    cout << "I-Test4: " << canJump(n4) << "  (expected 0)" << endl;

    vector<int> n5 = {2, 3, 1, 1, 4};
    cout << "\nII-Test1: " << jump(n5) << "  (expected 2)" << endl;

    vector<int> n6 = {2, 3, 0, 1, 4};
    cout << "II-Test2: " << jump(n6) << "  (expected 2)" << endl;

    vector<int> n7 = {1, 1, 1, 1};
    cout << "II-Test3: " << jump(n7) << "  (expected 3)" << endl;

    vector<int> n8 = {5, 9, 3, 2, 1, 0, 2, 3, 3, 1, 0};
    cout << "II-Test4: " << jump(n8) << "  (expected 3)" << endl;

    return 0;
}
