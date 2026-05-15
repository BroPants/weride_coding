/*
 * 题目：二叉树层次遍历（多变种）— 参考答案
 *
 * 变种1（按层）解题思路：
 *   BFS，每次循环处理当前层所有节点（size = q.size()），
 *   将下一层节点入队。
 *
 * 变种2（锯齿）解题思路：
 *   与变种1相同，额外用 level 计数器判断奇偶层，偶数层 reverse。
 *
 * 变种3（最大宽度）解题思路：
 *   BFS，每个节点携带"位置编号"（类似堆数组编号）：
 *     左子 = 2*pos，右子 = 2*pos+1
 *   每层宽度 = 末节点pos - 首节点pos + 1
 *   注意：位置编号可能溢出，需减去每层首节点编号归一化。
 *
 * 时间复杂度：均 O(n)
 * 空间复杂度：O(n)（队列）
 *
 * 面试追问：
 * Q1：最大宽度为什么要归一化编号？
 * A1：完全二叉树最深层编号可达 2^h，h 很大时会 uint64_t 溢出。
 *     每层减去该层最小编号，保证编号从 0 开始，避免溢出。
 *
 * Q2：锯齿遍历可以不用 reverse 吗？
 * A2：可以用 deque，奇数层 push_front，偶数层 push_back，
 *     避免 O(n) reverse 开销。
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

// 变种1
vector<vector<int>> levelOrder(TreeNode* root) {
    if (!root) return {};
    vector<vector<int>> res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int sz = q.size();
        vector<int> level;
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
        res.push_back(level);
    }
    return res;
}

// 变种2
vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
    if (!root) return {};
    vector<vector<int>> res;
    queue<TreeNode*> q;
    q.push(root);
    int lv = 0;
    while (!q.empty()) {
        int sz = q.size();
        vector<int> level;
        for (int i = 0; i < sz; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);
            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }
        if (lv % 2 == 1) reverse(level.begin(), level.end());
        res.push_back(level);
        lv++;
    }
    return res;
}

// 变种3
int widthOfBinaryTree(TreeNode* root) {
    if (!root) return 0;
    int maxWidth = 0;
    queue<pair<TreeNode*, unsigned long long>> q;
    q.push({root, 0});
    while (!q.empty()) {
        int sz = q.size();
        unsigned long long first = q.front().second;
        unsigned long long last  = 0;
        for (int i = 0; i < sz; i++) {
            auto [node, pos] = q.front(); q.pop();
            unsigned long long cur = pos - first;  // 归一化防溢出
            last = cur;
            if (node->left)  q.push({node->left,  2*cur});
            if (node->right) q.push({node->right, 2*cur+1});
        }
        maxWidth = max(maxWidth, (int)(last + 1));
    }
    return maxWidth;
}

void print2D(const vector<vector<int>>& v) {
    for (auto& lv : v) {
        cout << "[";
        for (int i=0; i<(int)lv.size(); i++) { cout<<lv[i]; if(i+1<(int)lv.size()) cout<<","; }
        cout << "] ";
    }
    cout << endl;
}

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9); root->right = new TreeNode(20);
    root->right->left = new TreeNode(15); root->right->right = new TreeNode(7);

    cout << "变种1："; print2D(levelOrder(root));
    cout << "变种2："; print2D(zigzagLevelOrder(root));
    cout << "变种3：" << widthOfBinaryTree(root) << "  (expected 2)" << endl;

    return 0;
}
