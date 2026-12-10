# =============================================
# 2124. Check if All A's Appears Before All B's
# Difficulty: Easy
# Tags: String
# URL:
# https://leetcode.com/problems/check-if-all-as-appears-before-all-bs/
# 2 approaches, brute force -> optimal. Each
# block below is a complete class Solution:
# paste ONE of them into LeetCode.
# =============================================

# ---------------------------------------------
# Approach 1 of 2: Check Every Pair
# Time: O(n²) Space: O(1)
# ---------------------------------------------
class Solution:
    def checkString(self, s: str) -> bool:
        n = len(s)
        # try every pair i before j
        for i in range(n):
            for j in range(i + 1, n):
                # a 'b' with an 'a' after it
                if s[i] == 'b' and s[j] == 'a':
                    return False
        return True

# ---------------------------------------------
# Approach 2 of 2: Check Neighbours (optimal)
# Time: O(n) Space: O(1)
# ---------------------------------------------
class Solution:
    def checkString(self, s: str) -> bool:
        # check each neighbouring pair
        for i in range(1, len(s)):
            # a 'b' right before an 'a'
            if s[i - 1] == 'b' and s[i] == 'a':
                return False
        return True
