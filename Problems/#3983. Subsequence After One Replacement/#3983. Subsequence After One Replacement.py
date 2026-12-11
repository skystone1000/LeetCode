# =======================================================
# 3983. Subsequence After One Replacement
# Difficulty: Medium
# Tags: Two Pointers, String
# URL:
# https://leetcode.com/problems/subsequence-after-one-replacement/
# 2 approaches, brute force -> optimal. Each block below
# is a complete class Solution: paste ONE of them into
# LeetCode.
# =======================================================

# -------------------------------------------------------
# Approach 1 of 2: Try Every Replacement
# Time: O(n·m) Space: O(1)
# -------------------------------------------------------
class Solution:
    def canMakeSubsequence(self, s: str, t: str) -> bool:
        n = len(s)
        m = len(t)
        # try a wildcard at every index of s
        for k in range(n):
            i = 0
            j = 0
            while i < n and j < m:
                # k matches any letter
                if i == k or s[i] == t[j]:
                    i += 1
                j += 1
            if i == n:
                return True
        return False

# -------------------------------------------------------
# Approach 2 of 2: Prefix and Suffix Matching (optimal)
# Time: O(n + m) Space: O(n)
# -------------------------------------------------------
class Solution:
    def canMakeSubsequence(self, s: str, t: str) -> bool:
        n = len(s)
        m = len(t)
        left = [0] * n
        right = [0] * n
        # left[i]: first free spot in t for s[i]
        j = 0
        for i in range(n):
            left[i] = j
            while j < m and t[j] != s[i]:
                j += 1
            j += 1
        # right[i]: start of the rest after s[i]
        j = m - 1
        for i in range(n - 1, -1, -1):
            right[i] = j + 1
            while j >= 0 and t[j] != s[i]:
                j -= 1
            j -= 1
        # a free spot between the halves
        for i in range(n):
            if left[i] < right[i]:
                return True
        return False
