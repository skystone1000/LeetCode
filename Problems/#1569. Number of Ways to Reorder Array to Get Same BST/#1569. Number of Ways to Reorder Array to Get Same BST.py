# =================================================================
# 1569. Number of Ways to Reorder Array to Get Same BST
# Difficulty: Hard
# Tags: Binary Search Tree, Combinatorics, Divide and Conquer,
# Dynamic Programming, Math, Array, Tree, Binary Tree, Memoization,
# Union-Find, Fermat's Little Theorem
# URL:
# https://leetcode.com/problems/number-of-ways-to-reorder-array-to-get-same-bst/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# =================================================================

# -----------------------------------------------------------------
# Approach 1 of 2: Try Every Order
# Time: O(n! · n²) Space: O(n)
# -----------------------------------------------------------------
from itertools import permutations


class Solution:
    def numOfWays(self, nums: list[int]) -> int:
        # parent[v]: the node v hangs from
        def shape(order):
            parent, kids = {}, {}
            for v in order[1:]:
                cur = order[0]
                # walk down to an empty slot
                while (cur, v < cur) in kids:
                    cur = kids[(cur, v < cur)]
                kids[(cur, v < cur)] = v
                parent[v] = cur
            return parent

        target = shape(nums)
        # try every order of the values
        count = sum(shape(p) == target for p in permutations(nums))
        # the original order is not a reorder
        return (count - 1) % (10**9 + 7)

# -----------------------------------------------------------------
# Approach 2 of 2: Interleave the Two Halves (optimal)
# Time: O(n²) Space: O(n²)
# -----------------------------------------------------------------
import sys


class Solution:
    def numOfWays(self, nums: list[int]) -> int:
        MOD = 10**9 + 7
        n = len(nums)
        # Pascal's triangle: C[i][j] is i choose j
        C = [[0] * (n + 1) for _ in range(n + 1)]
        for i in range(n + 1):
            C[i][0] = 1
            for j in range(1, i + 1):
                C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD

        def ways(a):
            if len(a) <= 2:
                return 1
            # the root splits the rest in two
            left = [x for x in a if x < a[0]]
            right = [x for x in a if x > a[0]]
            # pick the left half's seats, then order each half
            r = C[len(a) - 1][len(left)]
            return r * ways(left) % MOD * ways(right) % MOD

        # a sorted input recurses a thousand deep
        sys.setrecursionlimit(5000)
        # every order counted, minus the original
        return (ways(nums) - 1) % MOD
