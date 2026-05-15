/*
 * 题目：二叉树的直径 — 参考答案
 *
 * 解题思路（后序 DFS）：
 *   对每个节点 u，定义 depth(u) = 以 u 为根的子树最大深度（边数）。
 *   过 u 的最长路径 = depth(left) + depth(right)。
 *   DFS 后序遍历，在计算 depth 的同时更新全局最大直径。
 *
 * 时间复杂度：O(n)，每个节点访问一次
 * 空间复杂度：O(h)，递归栈深度，h 为树高
 *             最坏 O(n)（链状树），最好 O(logn)（平衡树）
 *
 * 面试追问：
 * Q1：为什么不能只看经过根节点的路径？
 * A1：直径可以是任意路径，不要求过根。例如一棵左偏树，
 *     直径完全在左子树内，不经过根节点。
 *
 * Q2：迭代版本如何实现？
 * A2：后序迭代遍历（用栈模拟），维护一个 depth map 存每个节点深度，
 *     访问节点时更新答案。
 *
 * Q3：如果是带权树（边有权重），直径如何计算？
 * A3：将 depth 改为"最大权重和"，转移方程相同，
 *     dp[u] = max(dp[left]+w_left, dp[right]+w_right)。
 */

#include <iostream>
#include <algorithm>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

int dfs(TreeNode* node, int& diameter) {
    if (!node) return 0;
    int l = dfs(node->left, diameter);
    int r = dfs(node->right, diameter);
    diameter = max(diameter, l + r);
    return 1 + max(l, r);
}

int diameterOfBinaryTree(TreeNode* root) {
    int diameter = 0;
    dfs(root, diameter);
    return diameter;
}

int main() {
    TreeNode* t1 = new TreeNode(1);
    t1->left = new TreeNode(2); t1->right = new TreeNode(3);
    t1->left->left = new TreeNode(4); t1->left->right = new TreeNode(5);
    cout << "Test1: " << diameterOfBinaryTree(t1) << "  (expected 3)" << endl;

    TreeNode* t2 = new TreeNode(1);
    cout << "Test2: " << diameterOfBinaryTree(t2) << "  (expected 0)" << endl;

    TreeNode* t3 = new TreeNode(1);
    t3->left = new TreeNode(2);
    t3->left->left = new TreeNode(3);
    t3->left->left->left = new TreeNode(4);
    t3->left->left->left->left = new TreeNode(5);
    cout << "Test3: " << diameterOfBinaryTree(t3) << "  (expected 4)" << endl;

    TreeNode* t4 = new TreeNode(1);
    t4->left = new TreeNode(2);
    t4->left->left = new TreeNode(3); t4->left->right = new TreeNode(4);
    t4->left->left->left = new TreeNode(5);
    t4->left->right->right = new TreeNode(6);
    cout << "Test4: " << diameterOfBinaryTree(t4) << "  (expected 4)" << endl;

    return 0;
}
