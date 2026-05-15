/*
 * 题目：反转链表指定区间 [m, n]（文远知行技术面真题）
 *
 * 描述：
 *   给定单链表的头节点 head，以及两个整数 m 和 n（1 ≤ m ≤ n ≤ 链表长度），
 *   反转从第 m 个到第 n 个节点（包含两端），返回新链表头节点。
 *   要求：空间复杂度 O(1)，即原地反转，不创建新节点。
 *
 * 示例：
 *   输入：1→2→3→4→5，m=2，n=4
 *   输出：1→4→3→2→5
 *
 * 关键技巧：
 *   - 使用 dummy 节点避免头节点被反转时的特殊处理
 *   - "穿针引线"法：用 prev 指向待反转区间前驱，start 指向区间头
 *     每次把 start->next 移到 prev->next 位置
 *
 * 坑点：
 *   - m=1 时头节点被反转，必须用 dummy 节点
 *   - 各指针 nullptr 判断
 */

#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// 辅助：从数组构建链表
ListNode* buildList(initializer_list<int> vals) {
    ListNode dummy(0);
    ListNode* cur = &dummy;
    for (int v : vals) {
        cur->next = new ListNode(v);
        cur = cur->next;
    }
    return dummy.next;
}

// 辅助：打印链表
void printList(ListNode* head) {
    while (head) {
        cout << head->val;
        if (head->next) cout << "→";
        head = head->next;
    }
    cout << endl;
}

// TODO: 反转链表 [m, n] 区间
ListNode* reverseBetween(ListNode* head, int m, int n) {
    return head;
}

int main() {
    // 测试1：标准情况
    ListNode* l1 = buildList({1, 2, 3, 4, 5});
    cout << "Test1 before: "; printList(l1);
    l1 = reverseBetween(l1, 2, 4);
    cout << "Test1 after:  "; printList(l1);
    cout << "       (expected: 1→4→3→2→5)" << endl;

    // 测试2：m=1（头节点被反转）
    ListNode* l2 = buildList({1, 2, 3, 4, 5});
    cout << "\nTest2 before: "; printList(l2);
    l2 = reverseBetween(l2, 1, 3);
    cout << "Test2 after:  "; printList(l2);
    cout << "       (expected: 3→2→1→4→5)" << endl;

    // 测试3：m=n（单节点，无需反转）
    ListNode* l3 = buildList({1, 2, 3});
    cout << "\nTest3 before: "; printList(l3);
    l3 = reverseBetween(l3, 2, 2);
    cout << "Test3 after:  "; printList(l3);
    cout << "       (expected: 1→2→3)" << endl;

    // 测试4：整个链表反转
    ListNode* l4 = buildList({1, 2, 3, 4});
    cout << "\nTest4 before: "; printList(l4);
    l4 = reverseBetween(l4, 1, 4);
    cout << "Test4 after:  "; printList(l4);
    cout << "       (expected: 4→3→2→1)" << endl;

    return 0;
}
