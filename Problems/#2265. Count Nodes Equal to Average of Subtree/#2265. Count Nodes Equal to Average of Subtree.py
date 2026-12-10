# ============================================================
# 2265. Count Nodes Equal to Average of Subtree
# Difficulty : Medium
# Tags       : Tree, Depth-First Search, Binary Tree
# URL        : https://leetcode.com/problems/count-nodes-equal-to-average-of-subtree/
# ============================================================
class Solution:
    def averageOfSubtree(self, root: TreeNode) -> int:
        self.ans = 0

        # Returns (sum, count) for the subtree rooted at t. Every node's own
        # answer is decided on the way back up, from what its children
        # returned, so no subtree is ever walked twice.
        def dfs(t):
            if not t:
                return (0, 0)
            ls, lc = dfs(t.left)
            rs, rc = dfs(t.right)
            s = ls + rs + t.val
            c = lc + rc + 1
            # Python's / is float division and // is the floor. The statement
            # asks for the floor, and values are non-negative, so // is right.
            if t.val == s // c:
                self.ans += 1
            return (s, c)

        dfs(root)
        return self.ans
