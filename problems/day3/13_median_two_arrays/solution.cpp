/*
 * 题目：两个有序数组的中位数 — 参考答案
 *
 * 解题思路（二分法，O(log(m+n))）：
 *   对较短数组 A（长度m）做二分，找分割点 i：
 *     - A 的左侧有 i 个元素，B 的左侧有 half-i 个元素
 *     - half = (m+n+1)/2（奇数时左边多一个）
 *   条件：maxLeftA <= minRightB && maxLeftB <= minRightA
 *   调整：若 maxLeftA > minRightB → i 太大，向左缩；反之向右扩。
 *
 * 时间复杂度：O(log(min(m,n)))
 * 空间复杂度：O(1)
 *
 * 面试追问：
 * Q1：为什么在较短数组上二分？
 * A1：保证 j = half - i ≥ 0，防止 B 的左侧索引越界。
 *     m ≤ n 则 half-i ∈ [0,n]。
 *
 * Q2：能否不用二分，用 O(m+n) 解法？
 * A2：合并两个有序数组后取中间元素，时间 O(m+n)，空间 O(m+n)。
 *     或双指针走 half 步，O(m+n) 时间 O(1) 空间。
 *
 * Q3：第k小元素的通用解法？
 * A3：每次排除两个数组各 k/2 个元素，递归或迭代，O(log k)。
 */

#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

double findMedianSortedArrays(vector<int>& A, vector<int>& B) {
    // 保证 A 是较短的那个
    if (A.size() > B.size()) swap(A, B);
    int m = A.size(), n = B.size();
    int half = (m + n + 1) / 2;

    int lo = 0, hi = m;
    while (lo <= hi) {
        int i = (lo + hi) / 2;     // A 的分割点
        int j = half - i;          // B 的分割点

        int maxLeftA  = (i == 0) ? INT_MIN : A[i-1];
        int minRightA = (i == m) ? INT_MAX : A[i];
        int maxLeftB  = (j == 0) ? INT_MIN : B[j-1];
        int minRightB = (j == n) ? INT_MAX : B[j];

        if (maxLeftA <= minRightB && maxLeftB <= minRightA) {
            // 找到正确分割
            int maxLeft  = max(maxLeftA,  maxLeftB);
            int minRight = min(minRightA, minRightB);
            if ((m + n) % 2 == 1) return maxLeft;
            return (maxLeft + minRight) / 2.0;
        } else if (maxLeftA > minRightB) {
            hi = i - 1;  // i 太大
        } else {
            lo = i + 1;  // i 太小
        }
    }
    return 0.0;
}

int main() {
    vector<int> a1={1,3},  b1={2};       cout<<"Test1: "<<findMedianSortedArrays(a1,b1)<<"  (expected 2.0)"<<endl;
    vector<int> a2={1,2},  b2={3,4};     cout<<"Test2: "<<findMedianSortedArrays(a2,b2)<<"  (expected 2.5)"<<endl;
    vector<int> a3={},     b3={1};       cout<<"Test3: "<<findMedianSortedArrays(a3,b3)<<"  (expected 1.0)"<<endl;
    vector<int> a4={},     b4={2,3};     cout<<"Test4: "<<findMedianSortedArrays(a4,b4)<<"  (expected 2.5)"<<endl;
    vector<int> a5={1,2,3},b5={4,5,6};  cout<<"Test5: "<<findMedianSortedArrays(a5,b5)<<"  (expected 3.5)"<<endl;
    vector<int> a6={1,3,5,7,9},b6={2,4,6,8,10}; cout<<"Test6: "<<findMedianSortedArrays(a6,b6)<<"  (expected 5.5)"<<endl;
    return 0;
}
