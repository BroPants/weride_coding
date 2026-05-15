/*
 * 题目：数组最小代价归零 — 参考答案
 *
 * 解题思路（贪心）：
 *   收集所有非零元素的下标，总数记为 cnt。
 *   尽量用免费配对（i < j）消耗两个非零位置：
 *     - 每次配对消耗 2 个位置，需要 left < right
 *     - cnt/2 次免费配对可以消耗 2*(cnt/2) 个位置
 *     - 若 cnt 为奇数，剩余 1 个位置无法配对，需花 1 枚金币
 *   因此答案 = cnt % 2（奇数则1，偶数则0）。
 *
 *   直觉理解：只要非零元素个数是偶数，总能从左到右配对，全部免费；
 *   奇数个则最后剩1个无法配对，花1枚金币。
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 *
 * 面试追问：
 * Q1：如果每次操作 a[i]=a[j]=0 都需要满足 a[i]==a[j] 怎么办？
 * A1：不同约束，需先统计每个值的出现次数，偶数免费，奇数多1枚。
 *     即 sum(count[v] % 2) 为总代价。
 *
 * Q2：如果免费操作要求严格 i<j（不允许相邻），结果会变吗？
 * A2：不影响，只要数组长度≥2，总能找到不相邻的对。
 */

#include <iostream>
#include <vector>
using namespace std;

int minCostToZero(vector<int>& a) {
    int cnt = 0;
    for (int x : a) if (x != 0) cnt++;
    return cnt % 2;
}

int main() {
    vector<int> a1 = {1, 0, 3, 2, 0};
    cout << "Test1: " << minCostToZero(a1) << "  (expected 1)" << endl;

    vector<int> a2 = {0, 0, 0};
    cout << "Test2: " << minCostToZero(a2) << "  (expected 0)" << endl;

    vector<int> a3 = {1, 0, 2};
    cout << "Test3: " << minCostToZero(a3) << "  (expected 0)" << endl;

    vector<int> a4 = {1, 2, 3, 4};
    cout << "Test4: " << minCostToZero(a4) << "  (expected 0)" << endl;

    vector<int> a5 = {5};
    cout << "Test5: " << minCostToZero(a5) << "  (expected 1)" << endl;

    return 0;
}
