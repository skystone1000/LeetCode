// ============================================================
// 2265. Count Nodes Equal to Average of Subtree
// Difficulty : Medium
// Tags       : Tree, Depth-First Search, Binary Tree
// URL        : https://leetcode.com/problems/count-nodes-equal-to-average-of-subtree/
// ============================================================
class Solution {
    int ans = 0;

    // Returns {sum, count} for the subtree rooted at t. Every node's own
    // answer is decided on the way back up, from what its children returned,
    // so no subtree is ever walked twice.
    pair<int, int> dfs(TreeNode* t) {
        if (!t) return {0, 0};
        auto [ls, lc] = dfs(t->left);
        auto [rs, rc] = dfs(t->right);
        int s = ls + rs + t->val;
        int c = lc + rc + 1;
        // Node.val >= 0, so every sum is non-negative and integer division
        // IS the floor the statement asks for. No rounding logic needed.
        if (t->val == s / c) ans++;
        return {s, c};
    }

public:
    int averageOfSubtree(TreeNode* root) {
        dfs(root);
        return ans;
    }
};
