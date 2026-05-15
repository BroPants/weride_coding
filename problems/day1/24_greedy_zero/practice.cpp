/*
 * 题目：数组最小代价归零（文远知行笔试贪心题）
 *
 * 描述：
 *   给定数组 a[]，每次可以选取两个下标 i 和 j 进行操作：
 *     - 若 i < j：操作免费（代价 0），令 a[i] = a[j] = 0
 *     - 若 i > j：操作消耗 1 个金币，令 a[i] = a[j] = 0
 *   同时规定每个位置最多参与一次操作（配对消耗后不再参与）。
 *   未参与配对的非零元素，每个额外消耗 1 个金币清零。
 *   求使所有元素归零的最小总代价。
 *
 * 贪心策略：
 *   将非零元素的下标按从左到右排列，尽量用 i<j 的免费配对消耗它们。
 *   每次配对需要消耗2个位置（1个较小下标 + 1个较大下标）。
 *   贪心从右向左扫描，尝试将当前位置与左边配对（免费），剩余单独清零（付费）。
 *
 * 示例：
 *   a = [1, 0, 3, 2, 0]，非零下标 = [0, 2, 3]
 *   配对 (0,2)：免费；剩余 [3] 单独清零：1枚金币
 *   总代价 = 1
 *
 * 注意：题目的精确规则可能有变体，以面试时实际描述为准。
 */

#include <iostream>
#include <vector>
using namespace std;

// TODO: 计算最小代价
int minCostToZero(vector<int>& a) {
    return 0;
}

int main() {
    // 测试1：3个非零，1个配对+1个单独
    vector<int> a1 = {1, 0, 3, 2, 0};
    cout << "Test1: " << minCostToZero(a1) << "  (expected 1)" << endl;

    // 测试2：全为0，不需要任何操作
    vector<int> a2 = {0, 0, 0};
    cout << "Test2: " << minCostToZero(a2) << "  (expected 0)" << endl;

    // 测试3：2个非零，配对免费
    vector<int> a3 = {1, 0, 2};
    cout << "Test3: " << minCostToZero(a3) << "  (expected 0)" << endl;

    // 测试4：4个非零，可以2次免费配对
    vector<int> a4 = {1, 2, 3, 4};
    cout << "Test4: " << minCostToZero(a4) << "  (expected 0)" << endl;

    // 测试5：1个非零，必须单独清零
    vector<int> a5 = {5};
    cout << "Test5: " << minCostToZero(a5) << "  (expected 1)" << endl;

    return 0;
}
