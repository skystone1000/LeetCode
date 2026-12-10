# =====================================================================
# 3331. Find Subtree Sizes After Changes
# Difficulty: Medium
# Tags: Array, Hash Table, String, Tree, Depth-First Search
# URL: https://leetcode.com/problems/find-subtree-sizes-after-changes/
# 2 approaches, brute force -> optimal. Each block below is a complete
# class Solution: paste ONE of them into LeetCode.
# =====================================================================

# ---------------------------------------------------------------------
# Approach 1 of 2: Walk Up From Every Node
# Time: O(n²) Space: O(n)
# ---------------------------------------------------------------------
class Solution:
    def findSubtreeSizes(self, parent: List[int], s: str) -> List[int]:
        n = len(parent)
        new_parent = parent[:]
        for x in range(1, n):
            # walk up until a node with the same letter
            y = parent[x]
            while y != -1 and s[y] != s[x]:
                y = parent[y]
            if y != -1:
                new_parent[x] = y
        # every node counts itself
        size = [1] * n
        for x in range(1, n):
            # add x to every ancestor in the new tree
            y = new_parent[x]
            while y != -1:
                size[y] += 1
                y = new_parent[y]
        return size

# ---------------------------------------------------------------------
# Approach 2 of 2: Nearest Letter Table (optimal)
# Time: O(n) Space: O(n)
# ---------------------------------------------------------------------
class Solution:
    def findSubtreeSizes(self, parent: List[int], s: str) -> List[int]:
        n = len(parent)
        children = [[] for _ in range(n)]
        for x in range(1, n):
            children[parent[x]].append(x)
        # order: every parent before its children
        order = [0]
        for i in range(n):
            for child in children[order[i]]:
                order.append(child)
        # nearest[x][c]: closest c at or above x
        nearest = [None] * n
        nearest[0] = [-1] * 26
        nearest[0][ord(s[0]) - ord('a')] = 0
        new_parent = parent[:]
        for i in range(1, n):
            x = order[i]
            c = ord(s[x]) - ord('a')
            above = nearest[parent[x]]
            if above[c] != -1:
                new_parent[x] = above[c]
            # copy the parent's row, then write x in
            nearest[x] = above[:]
            nearest[x][c] = x
        # backwards: children finish before parents
        size = [1] * n
        for i in range(n - 1, 0, -1):
            x = order[i]
            size[new_parent[x]] += size[x]
        return size
