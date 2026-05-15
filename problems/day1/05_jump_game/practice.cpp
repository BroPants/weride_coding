/*
 * 题目：跳跃游戏 I & II（文远知行笔试真题）
 *
 * 题目I（LeetCode 55）：
 *   给定数组 nums，nums[i] 表示从位置 i 最多可以跳 nums[i] 步。
 *   判断能否从下标0到达最后一个下标。
 *   示例：[2,3,1,1,4] → true；[3,2,1,0,4] → false
 *
 * 题目II（LeetCode 45）：
 *   假设一定能到达终点，求最少跳几次。
 *   示例：[2,3,1,1,4] → 2（0→1→4）
 *
 * 解题思路I（贪心）：
 *   维护 maxReach = 当前能到达的最远位置
 *   遍历每个位置，若当前位置超过 maxReach 则无法到达
 *
 * 解题思路II（贪心）：
 *   维护当前边界 curEnd 和下一步最远 farthest
 *   当 i 到达 curEnd 时，跳数+1，curEnd = farthest
 */

#include <iostream>
#include <vector>
using namespace std;

// TODO: 题目I - 能否到达终点
bool canJump(vector<int>& nums) {
    return false;
}

// TODO: 题目II - 最少跳几次
int jump(vector<int>& nums) {
    return 0;
}

int main() {
    // 题目I 测试
    vector<int> n1 = {2, 3, 1, 1, 4};
    cout << "I-Test1: " << canJump(n1) << "  (expected 1/true)" << endl;

    vector<int> n2 = {3, 2, 1, 0, 4};
    cout << "I-Test2: " << canJump(n2) << "  (expected 0/false)" << endl;

    vector<int> n3 = {0};
    cout << "I-Test3: " << canJump(n3) << "  (expected 1/true, 单元素)" << endl;

    vector<int> n4 = {1, 0, 0};
    cout << "I-Test4: " << canJump(n4) << "  (expected 0/false)" << endl;

    // 题目II 测试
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
