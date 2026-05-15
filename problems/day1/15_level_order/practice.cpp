/*
 * 题目：二叉树层次遍历（多变种）
 *
 * 变种1（LeetCode 102）：按层返回节点值，每层单独一个 vector
 * 变种2（LeetCode 103）：锯齿形遍历（奇数层从左到右，偶数层从右到左）
 * 变种3（LeetCode 662）：最大宽度（某层最左到最右节点之间的宽度，含空节点）
 *
 * 标准 BFS 框架：
 *   queue<TreeNode*> q;
 *   q.push(root);
 *   while (!q.empty()) {
 *       int size = q.size();  // 当前层节点数
 *       for (int i=0; i<size; i++) { ... }
 *   }
 *
 * 示例树：
 *       3
 *      / \
 *     9  20
 *       /  \
 *      15    7
 *
 * 变种1输出：[[3], [9, 20], [15, 7]]
 * 变种2输出：[[3], [20, 9], [15, 7]]（锯齿）
 * 变种3输出：2（第2层宽度为2）
 */

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// TODO: 变种1 - 按层遍历
vector<vector<int>> levelOrder(TreeNode* root) {
    return {};
}

// TODO: 变种2 - 锯齿形遍历
vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
    return {};
}

// TODO: 变种3 - 每层最大宽度
int widthOfBinaryTree(TreeNode* root) {
    return 0;
}

void print2D(const vector<vector<int>>& v) {
    for (auto& level : v) {
        cout << "[";
        for (int i = 0; i < (int)level.size(); i++) {
            cout << level[i];
            if (i + 1 < (int)level.size()) cout << ",";
        }
        cout << "] ";
    }
    cout << endl;
}

int main() {
    //       3
    //      / \
    //     9  20
    //       /  \
    //      15    7
    TreeNode* root = new TreeNode(3);
    root->left  = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left  = new TreeNode(15);
    root->right->right = new TreeNode(7);

    cout << "变种1（按层）：";
    print2D(levelOrder(root));
    cout << "  (expected [[3],[9,20],[15,7]])" << endl;

    cout << "变种2（锯齿）：";
    print2D(zigzagLevelOrder(root));
    cout << "  (expected [[3],[20,9],[15,7]])" << endl;

    cout << "变种3（最大宽度）：" << widthOfBinaryTree(root)
         << "  (expected 2)" << endl;

    // 单节点
    TreeNode* single = new TreeNode(1);
    cout << "\n单节点 变种1："; print2D(levelOrder(single));
    cout << "单节点 变种2："; print2D(zigzagLevelOrder(single));
    cout << "单节点 变种3：" << widthOfBinaryTree(single) << "  (expected 1)" << endl;

    // nullptr
    cout << "\nnullptr 变种1："; print2D(levelOrder(nullptr));

    return 0;
}
