# ==============================================================
# 2243. Calculate Digit Sum of a String
# Difficulty: Easy
# Tags: String, Simulation
# URL:
# https://leetcode.com/problems/calculate-digit-sum-of-a-string/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ==============================================================

# --------------------------------------------------------------
# Approach 1 of 2: Cut Out Each Group
# Time: O(n log_k n) Space: O(n)
# --------------------------------------------------------------
class Solution:
    def digitSum(self, s: str, k: int) -> str:
        # keep going while s is too long
        while len(s) > k:
            next_s = ""
            for i in range(0, len(s), k):
                # cut out one group
                group = s[i:i + k]
                total = 0
                for c in group:
                    total += int(c)
                next_s += str(total)
            s = next_s
        return s

# --------------------------------------------------------------
# Approach 2 of 2: One Pass Per Round (optimal)
# Time: O(n log_k n) Space: O(n)
# --------------------------------------------------------------
class Solution:
    def digitSum(self, s: str, k: int) -> str:
        # keep going while s is too long
        while len(s) > k:
            next_s = ""
            total = 0
            for i in range(len(s)):
                # add this digit to the group
                total += int(s[i])
                # a group ends every k digits
                group_ends = (i + 1) % k == 0 or i + 1 == len(s)
                if group_ends:
                    next_s += str(total)
                    total = 0
            s = next_s
        return s
