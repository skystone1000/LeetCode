// ============================================================
// 2265. Count Nodes Equal to Average of Subtree
// Difficulty : Medium
// Tags       : Tree, Depth-First Search, Binary Tree
// URL        : https://leetcode.com/problems/count-nodes-equal-to-average-of-subtree/
// ============================================================
class Solution {
    private int ans = 0;

    // Returns {sum, count} for the subtree rooted at t. Every node's own
    // answer is decided on the way back up, from what its children returned,
    // so no subtree is ever walked twice.
    private int[] dfs(TreeNode t) {
        if (t == null) return new int[] {0, 0};
        int[] l = dfs(t.left);
        int[] r = dfs(t.right);
        int s = l[0] + r[0] + t.val;
        int c = l[1] + r[1] + 1;
        // Node.val >= 0, so every sum is non-negative and integer division
        // IS the floor the statement asks for. No rounding logic needed.
        if (t.val == s / c) ans++;
        return new int[] {s, c};
    }

    public int averageOfSubtree(TreeNode root) {
        dfs(root);
        return ans;
    }
}
