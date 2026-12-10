# =====================================================
# 3863. Minimum Operations to Sort a String
# Difficulty: Medium
# Tags: String, Sorting, Greedy
# URL:
# https://leetcode.com/problems/minimum-operations-to-sort-a-string/
# 2 approaches, brute force -> optimal. Each block
# below is a complete class Solution: paste ONE of them
# into LeetCode.
# =====================================================

# -----------------------------------------------------
# Approach 1 of 2: Simulate the Two Sorts
# Time: O(n log n) Space: O(n)
# -----------------------------------------------------
class Solution:
    def minOperations(self, s: str) -> int:
        # the string we have to reach
        target = "".join(sorted(s))
        if s == target:
            return 0
        # only two windows ever matter
        def head(t):
            return "".join(sorted(t[:-1])) + t[-1]
        def tail(t):
            return t[0] + "".join(sorted(t[1:]))
        # try every order of up to three sorts
        level = [s]
        for ops in range(1, 4):
            nxt = []
            for t in level:
                for u in (head(t), tail(t)):
                    if u == target:
                        return ops
                    nxt.append(u)
            level = nxt
        # two letters out of order never sort
        return -1

# -----------------------------------------------------
# Approach 2 of 2: Check the Ends (optimal)
# Time: O(n) Space: O(1)
# -----------------------------------------------------
class Solution:
    def minOperations(self, s: str) -> int:
        n = len(s)
        # already sorted: nothing to do
        if all(s[i] <= s[i + 1] for i in range(n - 1)):
            return 0
        # two letters can't be sorted in parts
        if n == 2:
            return -1
        lo, hi = min(s), max(s)
        # one end already right: sort the rest
        if s[0] == lo or s[-1] == hi:
            return 1
        # carry lo to the front, or hi to the back
        if lo in s[:-1] or hi in s[1:]:
            return 2
        # lo only last, hi only first
        return 3
