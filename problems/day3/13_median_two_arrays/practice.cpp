/*
 * 题目：两个有序数组的中位数（LeetCode 4，文远知行面试题）
 *
 * 描述：
 *   给定两个有序整数数组 nums1 和 nums2，大小分别为 m 和 n，
 *   找出这两个有序数组的中位数。
 *   要求时间复杂度 O(log(m+n))。
 *
 * 思路（二分法）：
 *   在较短数组 nums1 上二分，找到一个分割点 i，使得：
 *     - nums1 的左半部分有 i 个元素
 *     - nums2 的左半部分有 (m+n+1)/2 - i 个元素
 *   满足：
 *     max(left_A) <= min(right_B)
 *     max(left_B) <= min(right_A)
 *   此时中位数 = (max(left_A, left_B) + min(right_A, right_B)) / 2
 *
 * 边界：
 *   - 空数组
 *   - 某个数组所有元素都在"左半部分"
 *   - 总数为奇/偶
 */

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// TODO: 实现 O(log(m+n)) 中位数
double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
    return 0.0;
}

int main() {
    // 测试1：经典例子
    vector<int> a1 = {1, 3}, b1 = {2};
    cout << "Test1: " << findMedianSortedArrays(a1, b1)
         << "  (expected 2.0)" << endl;

    // 测试2：偶数总数
    vector<int> a2 = {1, 2}, b2 = {3, 4};
    cout << "Test2: " << findMedianSortedArrays(a2, b2)
         << "  (expected 2.5)" << endl;

    // 测试3：一个空数组
    vector<int> a3 = {}, b3 = {1};
    cout << "Test3: " << findMedianSortedArrays(a3, b3)
         << "  (expected 1.0)" << endl;

    // 测试4：两个空+单元素
    vector<int> a4 = {}, b4 = {2, 3};
    cout << "Test4: " << findMedianSortedArrays(a4, b4)
         << "  (expected 2.5)" << endl;

    // 测试5：第一个数组全小于第二个
    vector<int> a5 = {1, 2, 3}, b5 = {4, 5, 6};
    cout << "Test5: " << findMedianSortedArrays(a5, b5)
         << "  (expected 3.5)" << endl;

    // 测试6：大数组
    vector<int> a6 = {1, 3, 5, 7, 9}, b6 = {2, 4, 6, 8, 10};
    cout << "Test6: " << findMedianSortedArrays(a6, b6)
         << "  (expected 5.5)" << endl;

    return 0;
}
