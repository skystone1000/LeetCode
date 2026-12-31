# ======================================================
# 1791. Find Center of Star Graph
# Difficulty: Easy
# Tags: Graph Theory
# URL:
# https://leetcode.com/problems/find-center-of-star-graph/
# 2 approaches, brute force -> optimal. Each block below
# is a complete class Solution: paste ONE of them into
# LeetCode.
# ======================================================

# ------------------------------------------------------
# Approach 1 of 2: Count Every Degree
# Time: O(n) Space: O(n)
# ------------------------------------------------------
class Solution:
    def findCenter(self, edges: list[list[int]]) -> int:
        # n nodes means n - 1 edges
        n = len(edges) + 1
        # degree[v] = edges touching v
        degree = [0] * (n + 1)
        for u, v in edges:
            degree[u] += 1
            degree[v] += 1
        # the center touches every edge
        for v in range(1, n + 1):
            if degree[v] == n - 1:
                return v
        return -1

# ------------------------------------------------------
# Approach 2 of 2: Compare the First Two Edges (optimal)
# Time: O(1) Space: O(1)
# ------------------------------------------------------
class Solution:
    def findCenter(self, edges: list[list[int]]) -> int:
        # the center is in every edge,
        # so it is in the first two
        a = edges[0][0]
        b = edges[0][1]
        # the end that edges[1] shares
        if a == edges[1][0] or a == edges[1][1]:
            return a
        return b
