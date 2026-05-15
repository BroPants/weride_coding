/*
 * 题目：二叉树的直径
 *
 * 描述：
 *   给定一棵二叉树，求其直径长度。
 *   直径 = 树中任意两节点间最长路径的边数。
 *   该路径可以不经过根节点。
 *
 * 示例：
 *       1
 *      / \
 *     2   3
 *    / \
 *   4   5
 *   直径 = 3（路径 4→2→1→3 或 5→2→1→3，均为3条边）
 *
 * 解题思路：
 *   对每个节点，直径候选 = 左子树深度 + 右子树深度
 *   DFS 计算每个节点的深度，同时更新全局最大直径
 *   时间复杂度：O(n)，空间复杂度：O(h)（递归栈，h为树高）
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

// TODO: 实现二叉树直径
int diameterOfBinaryTree(TreeNode* root) {
    return 0;
}

int main() {
    // 测试1：标准例子，直径=3
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    TreeNode* t1 = new TreeNode(1);
    t1->left  = new TreeNode(2);
    t1->right = new TreeNode(3);
    t1->left->left  = new TreeNode(4);
    t1->left->right = new TreeNode(5);
    cout << "Test1: " << diameterOfBinaryTree(t1) << "  (expected 3)" << endl;

    // 测试2：只有根节点
    TreeNode* t2 = new TreeNode(1);
    cout << "Test2: " << diameterOfBinaryTree(t2) << "  (expected 0)" << endl;

    // 测试3：链状树（左斜树），直径=4
    //  1→2→3→4→5
    TreeNode* t3 = new TreeNode(1);
    t3->left = new TreeNode(2);
    t3->left->left = new TreeNode(3);
    t3->left->left->left = new TreeNode(4);
    t3->left->left->left->left = new TreeNode(5);
    cout << "Test3: " << diameterOfBinaryTree(t3) << "  (expected 4)" << endl;

    // 测试4：直径不经过根节点
    //       1
    //      /
    //     2
    //    / \
    //   3   4
    //  /     \
    // 5       6
    TreeNode* t4 = new TreeNode(1);
    t4->left = new TreeNode(2);
    t4->left->left  = new TreeNode(3);
    t4->left->right = new TreeNode(4);
    t4->left->left->left   = new TreeNode(5);
    t4->left->right->right = new TreeNode(6);
    cout << "Test4: " << diameterOfBinaryTree(t4) << "  (expected 4)" << endl;

    return 0;
}
