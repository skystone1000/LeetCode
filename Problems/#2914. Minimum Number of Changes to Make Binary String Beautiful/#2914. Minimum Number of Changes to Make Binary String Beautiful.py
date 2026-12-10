# ======================================
# 2914. Minimum Number of Changes to
# Make Binary String Beautiful
# Difficulty: Medium
# Tags: String
# URL:
# https://leetcode.com/problems/minimum-number-of-changes-to-make-binary-string-beautiful/
# 2 approaches, brute force -> optimal.
# Each block below is a complete class
# Solution: paste ONE of them into
# LeetCode.
# ======================================

# --------------------------------------
# Approach 1 of 2: Grow Even Runs
# Time: O(n) Space: O(n)
# --------------------------------------
class Solution:
    def minChanges(self, s: str) -> int:
        chars = list(s)
        changes = 0
        # size of the current run
        run = 1
        for i in range(1, len(chars)):
            if chars[i] == chars[i - 1]:
                # same: the run grows
                run += 1
            elif run % 2 == 1:
                # odd: make it match
                chars[i] = chars[i - 1]
                changes += 1
                run += 1
            else:
                # even: start a new run
                run = 1
        return changes

# --------------------------------------
# Approach 2 of 2: Check Every Pair
# (optimal)
# Time: O(n) Space: O(1)
# --------------------------------------
class Solution:
    def minChanges(self, s: str) -> int:
        changes = 0
        # look at s two at a time
        for i in range(0, len(s), 2):
            # mixed pair: one change
            if s[i] != s[i + 1]:
                changes += 1
        return changes
