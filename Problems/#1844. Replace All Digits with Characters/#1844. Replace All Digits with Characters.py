# =================================================
# 1844. Replace All Digits with Characters
# Difficulty: Easy
# Tags: String
# URL:
# https://leetcode.com/problems/replace-all-digits-with-characters/
# 2 approaches, brute force -> optimal. Each block
# below is a complete class Solution: paste ONE of
# them into LeetCode.
# =================================================

# -------------------------------------------------
# Approach 1 of 2: Count Up One Step at a Time
# Time: O(n·d) Space: O(n)
# -------------------------------------------------
class Solution:
    def replaceDigits(self, s: str) -> str:
        res = list(s)
        for i in range(1, len(s), 2):
            c = s[i - 1]
            steps = int(s[i])
            # move one letter at a time
            for k in range(steps):
                c = chr(ord(c) + 1)
            res[i] = c
        return "".join(res)

# -------------------------------------------------
# Approach 2 of 2: Character Arithmetic (optimal)
# Time: O(n) Space: O(n)
# -------------------------------------------------
class Solution:
    def replaceDigits(self, s: str) -> str:
        res = list(s)
        for i in range(1, len(s), 2):
            # jump to the shifted letter
            res[i] = chr(ord(s[i - 1]) + int(s[i]))
        return "".join(res)
