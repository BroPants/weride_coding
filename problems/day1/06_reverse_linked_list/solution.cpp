/*
 * 题目：反转链表指定区间 [m, n] — 参考答案
 *
 * 解题思路（穿针引线法）：
 *   1. 创建 dummy 节点，dummy->next = head，防止头节点特殊处理
 *   2. prev 指针走 m-1 步，指向第 m-1 个节点（反转区间前驱）
 *   3. start = prev->next（反转区间的第一个节点，反转后它会是尾节点）
 *   4. then  = start->next（待移动节点）
 *   5. 循环 n-m 次：
 *        start->next = then->next
 *        then->next  = prev->next
 *        prev->next  = then
 *        then        = start->next
 *   6. 返回 dummy->next
 *
 * 时间复杂度：O(n)
 * 空间复杂度：O(1)
 *
 * 面试追问：
 * Q1：为什么必须用 dummy 节点？
 * A1：当 m=1 时头节点要被移动，dummy 使 prev 有合法的前驱，
 *     代码逻辑统一，无需特殊判断 m==1。
 *
 * Q2：每次循环具体发生了什么？
 * A2：每次将 then 节点"摘下来"插到 prev 后面（头插法），
 *     等效于依次把第 m+1, m+2, ..., n 个节点插到 m 节点前面。
 *
 * 图示（m=2, n=4）：
 *   初始：  dummy→1→[2→3→4]→5
 *   第1次：dummy→1→[3→2]→4→5
 *   第2次：dummy→1→[4→3→2]→5  完成
 */

#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* buildList(initializer_list<int> vals) {
    ListNode dummy(0);
    ListNode* cur = &dummy;
    for (int v : vals) { cur->next = new ListNode(v); cur = cur->next; }
    return dummy.next;
}

void printList(ListNode* head) {
    while (head) { cout << head->val; if (head->next) cout << "→"; head = head->next; }
    cout << endl;
}

ListNode* reverseBetween(ListNode* head, int m, int n) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* prev = &dummy;

    for (int i = 1; i < m; i++)
        prev = prev->next;

    ListNode* start = prev->next;
    ListNode* then  = start->next;

    for (int i = 0; i < n - m; i++) {
        start->next = then->next;
        then->next  = prev->next;
        prev->next  = then;
        then        = start->next;
    }
    return dummy.next;
}

int main() {
    ListNode* l1 = buildList({1,2,3,4,5});
    l1 = reverseBetween(l1, 2, 4);
    cout << "Test1: "; printList(l1); cout << "(expected 1→4→3→2→5)" << endl;

    ListNode* l2 = buildList({1,2,3,4,5});
    l2 = reverseBetween(l2, 1, 3);
    cout << "Test2: "; printList(l2); cout << "(expected 3→2→1→4→5)" << endl;

    ListNode* l3 = buildList({1,2,3});
    l3 = reverseBetween(l3, 2, 2);
    cout << "Test3: "; printList(l3); cout << "(expected 1→2→3)" << endl;

    ListNode* l4 = buildList({1,2,3,4});
    l4 = reverseBetween(l4, 1, 4);
    cout << "Test4: "; printList(l4); cout << "(expected 4→3→2→1)" << endl;

    return 0;
}
