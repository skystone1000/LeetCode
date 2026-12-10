# ============================================================
# 115. Distinct Subsequences
# Difficulty : Hard
# Tags       : String, Dynamic Programming
# URL        : https://leetcode.com/problems/distinct-subsequences/
# ============================================================
class Solution:
    def numDistinct(self, s: str, t: str) -> int:
        m = len(t)
        # dp[j] = ways to build t[:j] out of the part of s seen so far.
        dp = [0] * (m + 1)
        dp[0] = 1                      # empty target: one way, pick nothing
        for ch in s:
            # Backwards: dp[j] must read dp[j-1] as it was BEFORE this
            # character. Going forwards would overwrite dp[j-1] first.
            for j in range(m, 0, -1):
                if t[j - 1] == ch:
                    dp[j] += dp[j - 1]
        return dp[m]
